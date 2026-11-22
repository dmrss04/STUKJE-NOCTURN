#include "PluginEditor.h"
#include "ui/Metal.h"

using namespace ms::ui;
namespace id = ms::id;

//==============================================================================
// In-plugin "save preset" panel (scales with the UI, large name field).
class SaveOverlay : public juce::Component
{
public:
    SaveOverlay (const juce::String& initial, std::function<void (const juce::String&)> save, std::function<void()> close)
        : onSave (std::move (save)), onClose (std::move (close))
    {
        name.setFont (fMedium (18.0f));
        name.setText (initial, false);
        name.setJustification (juce::Justification::centredLeft);
        name.setIndents (12, 0);
        name.setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff050507));
        name.setColour (juce::TextEditor::textColourId, col::text);
        name.setColour (juce::TextEditor::highlightColourId, col::red.withAlpha (0.35f));
        name.setColour (juce::TextEditor::outlineColourId, juce::Colours::black);
        name.setColour (juce::TextEditor::focusedOutlineColourId, col::red);
        name.setColour (juce::CaretComponent::caretColourId, col::red);
        name.onReturnKey = [this] { commit(); };
        name.onEscapeKey = [this] { onClose(); };
        addAndMakeVisible (name);
        for (auto* b : { &saveBtn, &cancelBtn }) addAndMakeVisible (b);
        saveBtn.onClick = [this] { commit(); };
        cancelBtn.onClick = [this] { onClose(); };
    }
    void paint (juce::Graphics& g) override
    {
        g.fillAll (juce::Colours::black.withAlpha (0.62f));
        metal::drawPlate (g, box.toFloat(), 77);
        g.setFont (fSemi (12.0f, 0.25f)); g.setColour (col::silk);
        g.drawText ("SAVE PRESET", box.getX() + 28, box.getY() + 18, 300, 16, juce::Justification::left);
        g.setColour (col::red); g.fillRoundedRectangle ((float) box.getX() + 28, (float) box.getY() + 40, 26.0f, 2.5f, 1.0f);
        g.setFont (fRegular (11.0f)); g.setColour (col::inkDim);
        g.drawText ("Saved to Documents\\Stukje\\NOCTURN\\Presets", box.getX() + 28, box.getBottom() - 34, 360, 14, juce::Justification::left);
    }
    void resized() override
    {
        box = getLocalBounds().withSizeKeepingCentre (520, 200);
        auto r = box.reduced (28).withTrimmedTop (30);
        name.setBounds (r.removeFromTop (46));
        r.removeFromTop (16);
        auto row = r.removeFromTop (34);
        saveBtn.setBounds (row.removeFromRight (110));
        row.removeFromRight (10);
        cancelBtn.setBounds (row.removeFromRight (110));
    }
    void focusName() { name.grabKeyboardFocus(); name.selectAll(); }
    void mouseDown (const juce::MouseEvent& e) override { if (! box.contains (e.getPosition())) onClose(); }
private:
    void commit() { if (name.getText().trim().isNotEmpty()) onSave (name.getText()); onClose(); }
    juce::TextEditor name;
    juce::TextButton saveBtn { "SAVE" }, cancelBtn { "CANCEL" };
    juce::Rectangle<int> box;
    std::function<void (const juce::String&)> onSave;
    std::function<void()> onClose;
};

//==============================================================================
NocturnContent::NocturnContent (NocturnProcessor& p)
    : proc (p),
      scope (p.engine),
      filterDisplay (p.apvts),
      modEnvDisplay (p.apvts, id::eg1Delay, id::eg1A, id::eg1D, id::eg1S, id::eg1R, col::cyan),
      ampEnvDisplay (p.apvts, {}, id::eg2A, id::eg2D, id::eg2S, id::eg2R, col::red),
      patchBay (p.apvts),
      keyboard (p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    loadTheme();
    const auto R = col::red, C = col::cyan;

    // VCO 1
    selector (id::o1Wave); selector (id::o1Oct);
    knob (id::o1PW, "PULSE W"); knob (id::o1Level, "LEVEL");
    // VCO 2
    selector (id::o2Wave); selector (id::o2Oct); toggle (id::o2Sync, "SYNC");
    knob (id::o2Semi, "SEMI"); knob (id::o2Fine, "FINE"); knob (id::o2Level, "LEVEL");
    // Mixer
    knob (id::subLevel, "SUB"); knob (id::noiseLevel, "NOISE"); knob (id::noiseColor, "COLOR"); knob (id::drift, "DRIFT");
    // Filter
    knob (id::hpCut, "HP CUT"); knob (id::hpPeak, "HP PEAK"); knob (id::lpCut, "LP CUT"); knob (id::lpPeak, "LP PEAK");
    knob (id::fltDrive, "DRIVE"); knob (id::fltEnv, "EG AMT", C); knob (id::fltKey, "KEY", C); knob (id::fltVel, "VELO", C);
    // Envelopes
    knob (id::eg1Delay, "DELAY", C); knob (id::eg1A, "ATK", C); knob (id::eg1D, "DEC", C); knob (id::eg1S, "SUS", C); knob (id::eg1R, "REL", C);
    knob (id::eg2A, "ATK"); knob (id::eg2D, "DEC"); knob (id::eg2S, "SUS"); knob (id::eg2R, "REL"); knob (id::ampVel, "VELO");
    // LFOs
    const juce::StringArray lfoShort { "TRI", "SAW", "RMP", "SQR", "S&H", "DRF" };
    selector (id::lfo1Wave, C, lfoShort); toggle (id::lfo1Sync, "SYNC", C); combo (id::lfo1Div);
    knob (id::lfo1Rate, "RATE", C); knob (id::mgPitch, "> PITCH", C); knob (id::mgCutoff, "> CUTOFF", C);
    selector (id::lfo2Wave, C, lfoShort); toggle (id::lfo2Sync, "SYNC", C); combo (id::lfo2Div);
    knob (id::lfo2Rate, "RATE", C);
    // Voice
    selector (id::voiceMode, R, { "MONO", "LEGATO", "POLY" }); selector (id::unison, R, { "x1", "x2", "x3", "x4" });
    knob (id::uniDetune, "DETUNE"); knob (id::uniSpread, "SPREAD"); knob (id::bendRange, "BEND");
    // ESG
    knob (id::esgLevel, "INPUT", C); knob (id::esgSens, "SENS", C); knob (id::esgThresh, "THRESH", C); toggle (id::esgGate, "GATE", C);
    // FX
    selector (id::drvMode); knob (id::drvAmt, "AMOUNT"); knob (id::drvTone, "TONE"); knob (id::drvMix, "MIX");
    knob (id::choRate, "RATE"); knob (id::choDepth, "DEPTH"); knob (id::choMix, "MIX");
    combo (id::dlyDiv); knob (id::dlyFb, "FEEDBACK"); knob (id::dlyTone, "TONE"); knob (id::dlyMix, "MIX");
    knob (id::revSize, "SIZE"); knob (id::revDamp, "DAMP"); knob (id::revMix, "MIX");
    knob (id::masterVol, "MASTER");
    // Perform: glide + arpeggiator
    knob (id::glide, "GLIDE", col::red); selector (id::glideMode, col::red, { "ALWAYS", "LEGATO" });
    toggle (id::arpOn, "ARP", col::red); toggle (id::arpLatch, "LATCH", col::red);
    selector (id::arpMode, col::red); selector (id::arpOct, col::red, { "1 OCT", "2 OCT", "3 OCT", "4 OCT" });
    combo (id::arpDiv); knob (id::arpGate, "GATE", col::red); knob (id::arpSwing, "SWING", col::red);

    for (juce::Component* c : { (juce::Component*) &scope, (juce::Component*) &filterDisplay, (juce::Component*) &modEnvDisplay,
                                (juce::Component*) &ampEnvDisplay, (juce::Component*) &patchBay })
        addAndMakeVisible (c);

    for (auto* b : { &prevBtn, &nextBtn, &presetBtn, &saveBtn }) addAndMakeVisible (b);
    prevBtn.onClick = [this] { proc.presets.previous(); updatePresetLabel(); };
    nextBtn.onClick = [this] { proc.presets.next(); updatePresetLabel(); };
    presetBtn.onClick = [this] { showPresetMenu(); };
    saveBtn.onClick = [this] { savePreset(); };
    prevBtn.setTooltip ("Previous preset"); nextBtn.setTooltip ("Next preset"); saveBtn.setTooltip ("Save as user preset");

    applyKeyboardColours();
    keyboard.setLowestVisibleKey (24);
    keyboard.setWantsKeyboardFocus (false);
    addAndMakeVisible (keyboard);

    proc.presets.onPresetChanged = [this] { juce::MessageManager::callAsync ([sp = juce::Component::SafePointer<NocturnContent> (this)]
                                                                             { if (sp) sp->updatePresetLabel(); }); };
    updatePresetLabel();
    setSize (W, H);
    startTimerHz (12);
}

NocturnContent::~NocturnContent()
{
    proc.presets.onPresetChanged = nullptr;
    stopTimer();
}

Knob& NocturnContent::knob (const juce::String& pid, const juce::String& label, juce::Colour c)
{
    auto k = std::make_unique<Knob> (proc.apvts, pid, label, c);
    auto& ref = *k; addAndMakeVisible (ref); byId[pid] = &ref; owned.push_back (std::move (k));
    return ref;
}

Selector& NocturnContent::selector (const juce::String& pid, juce::Colour c, juce::StringArray labels)
{
    auto s = std::make_unique<Selector> (proc.apvts, pid, c, labels);
    auto& ref = *s; addAndMakeVisible (ref); byId[pid] = &ref; owned.push_back (std::move (s));
    return ref;
}

Toggle& NocturnContent::toggle (const juce::String& pid, const juce::String& label, juce::Colour c)
{
    auto t = std::make_unique<Toggle> (proc.apvts, pid, label, c);
    auto& ref = *t; addAndMakeVisible (ref); byId[pid] = &ref; owned.push_back (std::move (t));
    return ref;
}

juce::ComboBox& NocturnContent::combo (const juce::String& pid)
{
    auto cb = std::make_unique<juce::ComboBox>();
    if (auto* ch = dynamic_cast<juce::AudioParameterChoice*> (proc.apvts.getParameter (pid)))
        cb->addItemList (ch->choices, 1);
    auto& ref = *cb; addAndMakeVisible (ref); byId[pid] = &ref;
    comboAttachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (proc.apvts, pid, ref));
    owned.push_back (std::move (cb));
    return ref;
}

//==============================================================================
void NocturnContent::resized()
{
    sections.clear();
    auto at = [this] (const juce::String& pid) -> juce::Component& { return *byId.at (pid); };
    auto add = [this] (int x, int y, int w, int h, const char* idx, const char* title, juce::Colour c)
    { sections.add ({ { x, y, w, h }, idx, title, c }); return juce::Rectangle<int> (x, y, w, h); };
    // place a row of components evenly inside r
    auto row = [&] (juce::Rectangle<int> r, std::initializer_list<const char*> ids)
    {
        const int n = (int) ids.size(); const int w = r.getWidth() / n; int i = 0;
        for (auto* pid : ids) at (pid).setBounds (r.getX() + i++ * w, r.getY(), w, r.getHeight());
    };

    const int m = 14, gap = 8, top = 70;

    // ---- top bar -------------------------------------------------------------------
    presetBtn.setBounds (480, 16, 300, 30);
    prevBtn.setBounds (446, 16, 30, 30);
    nextBtn.setBounds (784, 16, 30, 30);
    saveBtn.setBounds (820, 16, 56, 30);
    scope.setBounds (1010, 12, 220, 40);
    at (id::masterVol).setBounds (1250, 7, 52, 54);

    // ---- row A ---------------------------------------------------------------------
    const int hA = 250;
    auto o1 = add (m, top, 230, hA, "01", "VCO I", col::red).reduced (12).withTrimmedTop (26);
    at (id::o1Wave).setBounds (o1.removeFromTop (28)); o1.removeFromTop (8);
    at (id::o1Oct).setBounds (o1.removeFromTop (28)); o1.removeFromTop (14);
    row (o1.removeFromTop (100), { "o1_pw", "o1_level" });

    auto o2 = add (m + 230 + gap, top, 290, hA, "02", "VCO II", col::red).reduced (12).withTrimmedTop (26);
    at (id::o2Wave).setBounds (o2.removeFromTop (28)); o2.removeFromTop (8);
    { auto r = o2.removeFromTop (28); at (id::o2Sync).setBounds (r.removeFromRight (74)); r.removeFromRight (8); at (id::o2Oct).setBounds (r); }
    o2.removeFromTop (14);
    row (o2.removeFromTop (100), { "o2_semi", "o2_fine", "o2_level" });

    auto mx = add (m + 230 + 290 + gap * 2, top, 200, hA, "03", "MIXER", col::red).reduced (12).withTrimmedTop (26);
    row (mx.removeFromTop (100), { "sub_level", "noise_level" });
    mx.removeFromTop (6);
    row (mx.removeFromTop (100), { "noise_color", "drift" });

    const int fx0 = m + 230 + 290 + 200 + gap * 3;
    auto fl = add (fx0, top, W - m - fx0, hA, "04", "FILTERS  HP > LP", col::red).reduced (12).withTrimmedTop (26);
    filterDisplay.setBounds (fl.removeFromTop (104)); fl.removeFromTop (8);
    row (fl.removeFromTop (92), { "hp_cut", "hp_peak", "lp_cut", "lp_peak", "flt_drive", "flt_env", "flt_key", "flt_vel" });

    // ---- row B ---------------------------------------------------------------------
    const int yB = top + hA + gap, hB = 232;
    int x = m;
    auto e1 = add (x, yB, 300, hB, "05", "MOD ENVELOPE", col::cyan).reduced (12).withTrimmedTop (26); x += 300 + gap;
    modEnvDisplay.setBounds (e1.removeFromTop (78)); e1.removeFromTop (12);
    row (e1.removeFromTop (88), { "eg1_delay", "eg1_a", "eg1_d", "eg1_s", "eg1_r" });

    auto e2 = add (x, yB, 270, hB, "06", "AMP ENVELOPE", col::red).reduced (12).withTrimmedTop (26); x += 270 + gap;
    ampEnvDisplay.setBounds (e2.removeFromTop (78)); e2.removeFromTop (12);
    row (e2.removeFromTop (88), { "eg2_a", "eg2_d", "eg2_s", "eg2_r", "amp_vel" });

    auto l1 = add (x, yB, 200, hB, "07", "LFO I", col::cyan).reduced (12).withTrimmedTop (26); x += 200 + gap;
    at (id::lfo1Wave).setBounds (l1.removeFromTop (26)); l1.removeFromTop (8);
    { auto r = l1.removeFromTop (26); at (id::lfo1Sync).setBounds (r.removeFromLeft (70)); r.removeFromLeft (6); at (id::lfo1Div).setBounds (r); }
    l1.removeFromTop (10);
    row (l1.removeFromTop (88), { "lfo1_rate", "mg_pitch", "mg_cutoff" });

    auto l2 = add (x, yB, 170, hB, "08", "LFO II", col::cyan).reduced (12).withTrimmedTop (26); x += 170 + gap;
    at (id::lfo2Wave).setBounds (l2.removeFromTop (26)); l2.removeFromTop (8);
    { auto r = l2.removeFromTop (26); at (id::lfo2Sync).setBounds (r.removeFromLeft (62)); r.removeFromLeft (6); at (id::lfo2Div).setBounds (r); }
    l2.removeFromTop (10);
    at (id::lfo2Rate).setBounds (l2.removeFromTop (88).withSizeKeepingCentre (80, 88));

    auto vc = add (x, yB, 180, hB, "09", "VOICE", col::red).reduced (12).withTrimmedTop (26); x += 180 + gap;
    at (id::voiceMode).setBounds (vc.removeFromTop (24)); vc.removeFromTop (6);
    at (id::unison).setBounds (vc.removeFromTop (24)); vc.removeFromTop (6);
    row (vc.removeFromTop (64), { "uni_detune", "uni_spread" });
    row (vc.removeFromTop (64), { "bend_range" });

    auto es = add (x, yB, W - m - x, hB, "10", "ESG", col::cyan).reduced (12).withTrimmedTop (26);
    row (es.removeFromTop (78), { "esg_level", "esg_sens" });
    es.removeFromTop (6);
    row (es.removeFromTop (78), { "esg_thresh" });
    at (id::esgGate).setBounds (es.removeFromTop (24).reduced (6, 0));

    // ---- row C ---------------------------------------------------------------------
    const int yC = yB + hB + gap, hC = 256;
    auto pbR = add (m, yC, 740, hC, "11", "PATCH BAY", col::cyan);
    patchBay.setBounds (pbR);

    const int fxX = m + 740 + gap, fxW = W - m - fxX;
    auto fxR = add (fxX, yC, fxW, hC, "12", "EFFECTS", col::red).reduced (12).withTrimmedTop (26);
    const int cw = fxR.getWidth() / 2, ch = fxR.getHeight() / 2;
    auto cell = [&] (int cx, int cy) { return juce::Rectangle<int> (fxR.getX() + cx * cw, fxR.getY() + cy * ch, cw, ch).reduced (4); };
    { auto r = cell (0, 0).withTrimmedTop (16); at (id::drvMode).setBounds (r.removeFromTop (22).withTrimmedLeft (60)); r.removeFromTop (2);
      row (r, { "drv_amt", "drv_tone", "drv_mix" }); }
    { auto r = cell (1, 0).withTrimmedTop (40); row (r, { "cho_rate", "cho_depth", "cho_mix" }); }
    { auto r = cell (0, 1).withTrimmedTop (16); at (id::dlyDiv).setBounds (r.removeFromTop (22).withTrimmedLeft (60).withWidth (90)); r.removeFromTop (2);
      row (r, { "dly_fb", "dly_tone", "dly_mix" }); }
    { auto r = cell (1, 1).withTrimmedTop (40); row (r, { "rev_size", "rev_damp", "rev_mix" }); }

    // ---- row D: perform (glide + arp) and keyboard ---------------------------------
    const int yD = yC + hC + gap, hD = H - yD - 12;
    auto pf = add (m, yD, 720, hD, "13", "PERFORM", col::red).reduced (12).withTrimmedTop (22);
    {
        auto glideCol = pf.removeFromLeft (84);
        at (id::glide).setBounds (glideCol);
        auto gm = pf.removeFromLeft (112).withTrimmedLeft (4);
        at (id::glideMode).setBounds (gm.withHeight (26).withY (gm.getY() + 6));
        pf.removeFromLeft (22);                                  // divider
        auto knobs = pf.removeFromRight (124);
        row (knobs, { "arp_gate", "arp_swing" });
        auto l1 = pf.withHeight (26).withY (pf.getY() + 6);
        auto l2 = l1.translated (0, 34);
        at (id::arpOn).setBounds (l1.removeFromLeft (66)); l1.removeFromLeft (6);
        at (id::arpLatch).setBounds (l1.removeFromLeft (76)); l1.removeFromLeft (6);
        at (id::arpMode).setBounds (l1.reduced (0, 0).withTrimmedRight (6));
        at (id::arpOct).setBounds (l2.removeFromLeft (230)); l2.removeFromLeft (8);
        at (id::arpDiv).setBounds (l2.removeFromLeft (90));
    }
    keyboard.setBounds (m + 720 + gap, yD + 4, W - 2 * m - 720 - gap, hD - 4);
    keyboard.setKeyWidth ((float) (W - 2 * m - 720 - gap) / 22.0f);
    keyboard.setLowestVisibleKey (36);
}

void NocturnContent::paint (juce::Graphics& g)
{
    // backdrop: dark brushed faceplate with a faint coloured glow
    const bool light = theme().light;
    g.drawImage (metal::backplate(), getLocalBounds().toFloat(), juce::RectanglePlacement::fillDestination);
    if (light) { g.setColour (juce::Colour (0xffb4b4ba).withAlpha (0.72f)); g.fillRect (getLocalBounds()); }
    else
    {
        g.setColour (juce::Colours::black.withAlpha (0.45f)); g.fillRect (getLocalBounds());
        juce::ColourGradient glow (col::redDeep.withAlpha (0.20f), 160, 0, juce::Colours::transparentBlack, 160, 420, true);
        g.setGradientFill (glow); g.fillRect (getLocalBounds());
    }
    juce::ColourGradient vignette (juce::Colours::transparentBlack, (float) W * 0.5f, (float) H * 0.45f, juce::Colours::black.withAlpha (light ? 0.22f : 0.45f), 0, 0, true);
    g.setGradientFill (vignette); g.fillRect (getLocalBounds());
    for (auto p : { juce::Point<float> (7, 7), juce::Point<float> ((float) W - 7, 7), juce::Point<float> (7, (float) H - 7), juce::Point<float> ((float) W - 7, (float) H - 7) })
        metal::drawScrew (g, p, 4.5f, 0.6f);

    // ---- header strip + machined nameplate -------------------------------------------
    metal::drawPlate (g, { 14.0f, 6.0f, (float) W - 28.0f, 56.0f }, 3, false);
    {
        const juce::Rectangle<float> np (28.0f, 13.0f, 330.0f, 42.0f);
        // recessed badge: dark anodised insert with a chamfered edge
        g.setColour (juce::Colours::black.withAlpha (0.7f)); g.fillRoundedRectangle (np.expanded (1.5f), 5.0f);
        {
            juce::Graphics::ScopedSaveState ss (g);
            juce::Path clip; clip.addRoundedRectangle (np, 4.0f); g.reduceClipRegion (clip);
            g.drawImage (metal::backplate(), np, juce::RectanglePlacement::fillDestination);
            g.setColour (juce::Colours::black.withAlpha (0.55f)); g.fillRect (np);
            g.setGradientFill (juce::ColourGradient (juce::Colours::black.withAlpha (0.6f), 0, np.getY(), juce::Colours::transparentBlack, 0, np.getY() + 7, false));
            g.fillRect (np);
        }
        g.setColour (juce::Colours::white.withAlpha (0.14f));
        g.drawLine (np.getX() + 4, np.getBottom() + 1.0f, np.getRight() - 4, np.getBottom() + 1.0f, 1.0f);
        metal::drawScrew (g, { np.getX() + 10, np.getCentreY() }, 3.6f, 0.4f);
        metal::drawScrew (g, { np.getRight() - 10, np.getCentreY() }, 3.6f, 2.1f);

        // engraved / stamped lettering
        auto stamp = [&g] (const juce::String& t, juce::Font f, juce::Rectangle<float> r, juce::Colour face)
        {
            g.setFont (f);
            g.setColour (juce::Colours::black.withAlpha (0.85f)); g.drawText (t, r.translated (0, -1.0f), juce::Justification::left);
            g.setColour (juce::Colours::white.withAlpha (0.16f)); g.drawText (t, r.translated (0, 1.0f), juce::Justification::left);
            g.setColour (face); g.drawText (t, r, juce::Justification::left);
        };
        g.setColour (col::red); g.fillRoundedRectangle (np.getX() + 24, np.getY() + 11.5f, 3.0f, 24.5f, 1.0f); // spans STUKJE cap-top to NOCTURN baseline
        stamp ("STUKJE", fSemi (8.5f, 0.45f), { np.getX() + 34, np.getY() + 9, 80, 10 }, juce::Colour (0xff9d9a94));
        stamp ("NOCTURN", fSemi (22.0f, 0.42f), { np.getX() + 33, np.getY() + 17, 200, 24 }, juce::Colour (0xffd9d6cf));
        // model designation, silkscreened
        g.setFont (fMedium (8.0f, 0.3f));
        g.setColour (juce::Colour (0xff8a8780));
        g.drawText ("MODEL N-01", (int) np.getRight() - 112, (int) np.getY() + 9, 90, 10, juce::Justification::right);
        g.setColour (juce::Colour (0xff6c6a65));
        g.drawText ("SEMI-MODULAR", (int) np.getRight() - 112, (int) np.getY() + 20, 90, 10, juce::Justification::right);
        g.drawText ("SYNTHESIZER", (int) np.getRight() - 112, (int) np.getY() + 30, 90, 10, juce::Justification::right);
        // power LED
        const juce::Point<float> led (np.getRight() - 128, np.getY() + 14);
        g.setColour (col::red.withAlpha (0.35f)); g.fillEllipse (led.x - 5, led.y - 5, 10, 10);
        g.setColour (col::red); g.fillEllipse (led.x - 2.5f, led.y - 2.5f, 5, 5);
    }

    // voice / level readout
    g.setFont (fMedium (9.5f, 0.2f));
    g.setColour (col::inkFaint); g.drawText ("VOICES", 900, 18, 60, 12, juce::Justification::left);
    g.setColour (voices > 0 ? col::accentInk : col::inkDim); g.setFont (fSemi (15.0f));
    g.drawText (juce::String (voices), 900, 30, 60, 18, juce::Justification::left);
    {
        auto meter = juce::Rectangle<float> (955, 20, 40, 6);
        g.setColour (col::bg); g.fillRoundedRectangle (meter, 3);
        g.setColour (col::line); g.drawRoundedRectangle (meter, 3, 1);
        const float lv = juce::jlimit (0.0f, 1.0f, level);
        g.setColour (lv > 0.89f ? col::amber : col::red);
        g.fillRoundedRectangle (meter.withWidth (meter.getWidth() * lv), 3);
        g.setColour (col::inkFaint); g.setFont (fMedium (9.5f, 0.2f));
        g.drawText ("OUT", 955, 30, 40, 14, juce::Justification::left);
    }

    // ---- sections ------------------------------------------------------------------
    int seed = 11;
    for (auto& s : sections)
    {
        auto r = s.r.toFloat();
        metal::drawPlate (g, r, seed++);
        // silkscreened header
        g.setColour (col::red); g.fillRoundedRectangle (r.getX() + 20, r.getY() + 13, 12, 2.5f, 1.0f);
        g.setColour (col::red.withAlpha (0.25f)); g.fillRoundedRectangle (r.getX() + 18, r.getY() + 11, 16, 6.5f, 3.0f);
        g.setFont (fSemi (9.5f, 0.2f)); g.setColour (col::accentInk);
        g.drawText (s.idx, (int) r.getX() + 38, (int) r.getY() + 7, 20, 14, juce::Justification::left);
        g.setFont (fSemi (11.0f, 0.22f)); g.setColour (col::silk.withAlpha (0.92f));
        g.drawText (s.title, (int) r.getX() + 58, (int) r.getY() + 7, 300, 14, juce::Justification::left);
    }

    // FX sub-labels
    if (auto* d = byId.count (id::drvAmt) ? byId[id::drvAmt] : nullptr)
    {
        juce::ignoreUnused (d);
        juce::Rectangle<int> fxr; for (auto& sec : sections) if (sec.idx == "12") fxr = sec.r;
        auto fx = fxr.reduced (12).withTrimmedTop (26);
        const int cw = fx.getWidth() / 2, ch = fx.getHeight() / 2;
        const char* names[] { "DRIVE", "CHORUS", "DELAY", "REVERB" };
        for (int i = 0; i < 4; ++i)
        {
            auto c = juce::Rectangle<int> (fx.getX() + (i % 2) * cw, fx.getY() + (i / 2) * ch, cw, ch).reduced (4);
            g.setColour (juce::Colours::black.withAlpha (0.28f)); g.fillRoundedRectangle (c.toFloat(), 6.0f);
            g.setColour (juce::Colours::black.withAlpha (0.7f)); g.drawRoundedRectangle (c.toFloat().reduced (0.5f), 6.0f, 1.0f);
            g.setColour (juce::Colours::white.withAlpha (0.07f)); g.drawLine ((float) c.getX() + 6, (float) c.getBottom() + 0.5f, (float) c.getRight() - 6, (float) c.getBottom() + 0.5f, 1.0f);
            g.setFont (fSemi (9.5f, 0.25f)); g.setColour (col::inkDim);
            g.drawText (names[i], c.getX() + 8, c.getY() + 18, 60, 14, juce::Justification::left);
        }
    }
}

//==============================================================================
void NocturnContent::timerCallback()
{
    const int v = proc.engine.activeVoices.load();
    const float l = proc.engine.outLevel.load();
    if (v != voices || std::abs (l - level) > 0.01f) { voices = v; level = l; repaint (890, 10, 120, 44); }

    auto dimIf = [this] (const char* knobId, const char* syncId)
    {
        const bool sync = proc.apvts.getRawParameterValue (syncId)->load() > 0.5f;
        if (auto* k = dynamic_cast<Knob*> (byId[knobId])) k->setDim (sync);
    };
    dimIf ("lfo1_rate", "lfo1_sync");
    dimIf ("lfo2_rate", "lfo2_sync");
    byId["lfo1_div"]->setAlpha (proc.apvts.getRawParameterValue ("lfo1_sync")->load() > 0.5f ? 1.0f : 0.4f);
    byId["lfo2_div"]->setAlpha (proc.apvts.getRawParameterValue ("lfo2_sync")->load() > 0.5f ? 1.0f : 0.4f);
}

void NocturnContent::applyKeyboardColours()
{
    const bool light = theme().light;
    keyboard.setColour (juce::MidiKeyboardComponent::whiteNoteColourId, light ? juce::Colour (0xffe9e9ec) : juce::Colour (0xff17171d));
    keyboard.setColour (juce::MidiKeyboardComponent::blackNoteColourId, light ? juce::Colour (0xff1a1a1f) : juce::Colour (0xff050507));
    keyboard.setColour (juce::MidiKeyboardComponent::keySeparatorLineColourId, light ? juce::Colour (0xff9a9aa2) : col::bg);
    keyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, col::red.withAlpha (0.25f));
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, col::red.withAlpha (0.75f));
    keyboard.setColour (juce::MidiKeyboardComponent::shadowColourId, juce::Colours::black.withAlpha (light ? 0.25f : 0.5f));
    keyboard.setColour (juce::MidiKeyboardComponent::upDownButtonBackgroundColourId, light ? juce::Colour (0xffc8c8cc) : col::panel);
    keyboard.setColour (juce::MidiKeyboardComponent::upDownButtonArrowColourId, col::inkDim);
    keyboard.setColour (juce::MidiKeyboardComponent::textLabelColourId, col::inkFaint);
    keyboard.repaint();
}

void NocturnContent::mouseMove (const juce::MouseEvent& e)
{
    setMouseCursor (nameplate.contains (e.position) ? juce::MouseCursor::PointingHandCursor : juce::MouseCursor::NormalCursor);
}

void NocturnContent::mouseDown (const juce::MouseEvent& e)
{
    if (nameplate.contains (e.position)) showThemeMenu();
}

void NocturnContent::showThemeMenu()
{
    juce::PopupMenu m;
    m.addSectionHeader ("ACCENT");
    m.addItem (1, "Violet", true, theme().accent == 0);
    m.addItem (2, "Red", true, theme().accent == 1);
    m.addSectionHeader ("FINISH");
    m.addItem (3, "Dark", true, ! theme().light);
    m.addItem (4, "Light", true, theme().light);
    m.showMenuAsync (juce::PopupMenu::Options().withTargetScreenArea (localAreaToGlobal (nameplate.toNearestInt()))
                                                .withMinimumWidth (180),
                     [sp = juce::Component::SafePointer<NocturnContent> (this)] (int r)
                     {
                         if (sp == nullptr || r <= 0) return;
                         auto t = theme();
                         if (r == 1) t.accent = 0; else if (r == 2) t.accent = 1;
                         else if (r == 3) t.light = false; else if (r == 4) t.light = true;
                         applyTheme (t.light, t.accent);
                         saveTheme();
                         sp->applyKeyboardColours();
                         sp->repaint();
                     });
}

void NocturnContent::updatePresetLabel()
{
    juce::String cat;
    const auto& entries = proc.presets.getEntries();
    const int idx = proc.presets.getCurrentIndex();
    if (juce::isPositiveAndBelow (idx, entries.size()) && entries[idx].name == proc.presets.getCurrentName())
        cat = entries[idx].category;
    presetBtn.setButtonText ((cat.isNotEmpty() ? cat + "   " : juce::String()) + proc.presets.getCurrentName().toUpperCase());
}

void NocturnContent::showPresetMenu()
{
    proc.presets.refresh();
    juce::PopupMenu menu;
    std::map<juce::String, juce::PopupMenu> cats;
    juce::StringArray order { "INIT", "BASS", "ACID", "ARP", "LEAD", "PAD", "SEQ", "FX", "USER" };
    const auto& entries = proc.presets.getEntries();
    for (int i = 0; i < entries.size(); ++i)
        cats[entries[i].category].addItem (i + 1, entries[i].name, true, i == proc.presets.getCurrentIndex());
    for (auto& c : order)
        if (cats.count (c))
        {
            if (c == "INIT") { menu.addItem (1, "Init", true, proc.presets.getCurrentIndex() == 0); menu.addSeparator(); continue; }
            menu.addSubMenu (c, cats[c]);
        }
    menu.addSeparator();
    menu.addItem (10000, "Open user preset folder");
    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&presetBtn).withMinimumWidth (presetBtn.getWidth()),
                        [this] (int r)
                        {
                            if (r == 10000) { auto d = ms::PresetManager::userDirectory(); d.createDirectory(); d.startAsProcess(); return; }
                            if (r > 0) { proc.presets.load (r - 1); updatePresetLabel(); }
                        });
}

void NocturnContent::savePreset()
{
    auto ov = std::make_unique<SaveOverlay> (proc.presets.getCurrentName(),
        [this] (const juce::String& n) { proc.presets.saveUser (n); },
        [this] { juce::MessageManager::callAsync ([sp = juce::Component::SafePointer<NocturnContent> (this)]
                 { if (sp) { sp->saveOverlay.reset(); sp->updatePresetLabel(); } }); });
    addAndMakeVisible (*ov);
    ov->setBounds (getLocalBounds());
    ov->focusName();
    saveOverlay = std::move (ov);
}

//==============================================================================
NocturnEditor::NocturnEditor (NocturnProcessor& p) : AudioProcessorEditor (p), content (p)
{
    setLookAndFeel (&lnf);
    juce::LookAndFeel::setDefaultLookAndFeel (&lnf);
    addAndMakeVisible (content);
    const double ratio = (double) NocturnContent::W / NocturnContent::H;
    setResizable (true, true);
    setResizeLimits ((int) (NocturnContent::W * 0.6), (int) (NocturnContent::H * 0.6),
                     (int) (NocturnContent::W * 1.6), (int) (NocturnContent::H * 1.6));
    if (auto* c = getConstrainer()) c->setFixedAspectRatio (ratio);
    setSize ((int) (NocturnContent::W * 0.9), (int) (NocturnContent::H * 0.9));
}

NocturnEditor::~NocturnEditor()
{
    juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
    setLookAndFeel (nullptr);
}

void NocturnEditor::resized()
{
    const float s = (float) getWidth() / (float) NocturnContent::W;
    content.setTransform (juce::AffineTransform::scale (s));
    content.setBounds (0, 0, NocturnContent::W, NocturnContent::H);
}
