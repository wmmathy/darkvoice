#include "EffectPreviewPanel.hpp"

EffectPreviewPanel::EffectPreviewPanel(DarkVoiceProcessor &processor,
                                       const darkvoice::PresetBank &bank,
                                       const juce::String &selected)
    : service_(processor.effectPreview()), processor_(processor), presets_(bank.presets()) {
    setName("Preset and effect previews");
    title_.setText("Compare whole presets or individual effects", juce::dontSendNotification);
    mode_.setName("Preview mode");
    mode_.addItem("Whole preset", 1);
    mode_.addItem("Single effect", 2);
    mode_.addItem("Compare A/B", 3);
    other_.setName("Preview preset B");
    preset_.setName("Preview preset");
    int initial = 1, wide = 0, original = 0;
    for (const auto &sound : presets_) {
        const auto id = preset_.getNumItems() + 1;
        preset_.addItem(sound.name + (sound.factory ? "  [factory]" : "  [user]"), id);
        other_.addItem(preset_.getItemText(id - 1), id);
        if (sound.id == "factory-double-tracked-rock-wide")
            wide = id;
        if (sound.id == "factory-double-tracked-rock")
            original = id;
        if (sound.id == selected)
            initial = id;
    }
    preset_.setSelectedId(initial, juce::dontSendNotification);
    other_.setSelectedId(initial == wide ? original : wide, juce::dontSendNotification);
    listenA_.onClick = [this] { listenTo(true); };
    listenB_.onClick = [this] { listenTo(false); };
    for (auto *button : {&listenA_, &listenB_})
        button->setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xffb52b38));
    mode_.setSelectedId(presets_.empty() ? 2 : 1, juce::dontSendNotification);
    for (const auto &definition : darkvoice::previewCatalog())
        effect_.addItem(juce::String::fromUTF8(definition.name.data(),
                                               static_cast<int>(definition.name.size())),
                        definition.id);
    effect_.setName("Preview effect");
    voice_.setName("Preview voice");
    source_.setName("Preview source");
    voice_.addItem("Male", 1);
    voice_.addItem("Female", 2);
    source_.addItem("Auto", 1);
    source_.addItem("Speech", 2);
    source_.addItem("Singing", 3);
    effect_.setSelectedItemIndex(0, juce::dontSendNotification);
    voice_.setSelectedId(1, juce::dontSendNotification);
    source_.setSelectedId(1, juce::dontSendNotification);
    mode_.onChange = other_.onChange = preset_.onChange = effect_.onChange = voice_.onChange =
        source_.onChange = [this] { selectionChanged(); };
    const auto step = [this](int offset) {
        auto &list = mode_.getSelectedId() == 1 ? preset_ : effect_;
        const int count = list.getNumItems();
        if (count < 2)
            return;
        const auto state = service_.status().state;
        list.setSelectedItemIndex((list.getSelectedItemIndex() + count + offset) % count,
                                  juce::sendNotificationSync);
        if (state == darkvoice::PreviewState::Playing ||
            state == darkvoice::PreviewState::Preparing)
            play_.onClick();
    };
    previous_.onClick = [step] { step(-1); };
    next_.onClick = [step] { step(1); };
    processed_.setToggleState(service_.status().processed, juce::dontSendNotification);
    processed_.onClick = [this] { service_.setProcessed(processed_.getToggleState()); };
    level_.setName("Preview level");
    level_.setRange(0, 1, .01);
    level_.setValue(service_.status().level, juce::dontSendNotification);
    level_.setSliderStyle(juce::Slider::LinearHorizontal);
    level_.setTextBoxStyle(juce::Slider::TextBoxRight, false, 70, 24);
    level_.onValueChange = [this] {
        (void)service_.setLevel(static_cast<float>(level_.getValue()));
    };
    play_.onClick = [this] {
        const bool whole = mode_.getSelectedId() != 2;
        const auto *definition = darkvoice::previewDefinition(
            static_cast<darkvoice::PreviewEffectId>(effect_.getSelectedId()));
        const auto voice = voice_.getSelectedId() == 2 ? darkvoice::PreviewVoice::Female
                                                       : darkvoice::PreviewVoice::Male;
        auto kind = source_.getSelectedId() == 2 ? darkvoice::PreviewSampleKind::Speech
                                                 : darkvoice::PreviewSampleKind::Singing;
        if (whole) {
            const auto index = static_cast<std::size_t>(preset_.getSelectedItemIndex());
            if (index >= presets_.size())
                return;
            std::optional<darkvoice::EngineParameters> alternate;
            if (comparing()) {
                const auto second = static_cast<std::size_t>(other_.getSelectedItemIndex());
                if (second >= presets_.size() || index == second)
                    return;
                alternate = processor_.previewSound(presets_[second].values);
            }
            (void)service_.requestPreset(processor_.previewSound(presets_[index].values), voice,
                                         kind, alternate);
        } else if (definition) {
            if (source_.getSelectedId() == 1)
                kind = definition->recommendedSample;
            (void)service_.request(definition->id, voice, kind);
        }
        timerCallback();
    };
    stop_.onClick = [this] {
        service_.stop();
        timerCallback();
    };
    notices_.setMultiLine(true);
    notices_.setReadOnly(true);
    notices_.setText(juce::String::fromUTF8(darkvoice::effectPreviewCredits().c_str()));
    credits_.onClick = [this] { notices_.setVisible(!notices_.isVisible()); };
    for (auto *component : std::initializer_list<juce::Component *>{
             &title_,     &help_,  &mode_,   &preset_,     &other_,       &listenA_, &listenB_,
             &previous_,  &next_,  &effect_, &voice_,      &source_,      &play_,    &stop_,
             &processed_, &level_, &status_, &levelLabel_, &progressBar_, &credits_})
        addAndMakeVisible(component);
    addChildComponent(notices_);
    setSize(620, 440);
    selectionChanged();
    startTimerHz(20);
}
EffectPreviewPanel::~EffectPreviewPanel() {
    stopTimer();
    service_.stop();
    if (comparing())
        service_.setProcessed(processed_.getToggleState());
}
void EffectPreviewPanel::listenTo(bool first) {
    listenA_.setToggleState(first, juce::dontSendNotification);
    listenB_.setToggleState(!first, juce::dontSendNotification);
    service_.setProcessed(first);
}
void EffectPreviewPanel::selectionChanged() {
    const bool whole = mode_.getSelectedId() != 2;
    service_.stop();
    const bool pair = comparing();
    if (pair)
        listenTo(true);
    else
        service_.setProcessed(processed_.getToggleState());
    listenA_.setVisible(pair);
    listenB_.setVisible(pair);
    other_.setVisible(pair);
    previous_.setVisible(!pair);
    next_.setVisible(!pair);
    processed_.setVisible(!pair);
    preset_.setVisible(whole);
    effect_.setVisible(!whole);
    source_.changeItemText(1, whole ? "Auto (singing)" : "Auto");
    resized();
    timerCallback();
}
void EffectPreviewPanel::paint(juce::Graphics &g) {
    g.fillAll(juce::Colour(0xff1c2229));
}
void EffectPreviewPanel::resized() {
    title_.setBounds(16, 8, getWidth() - 32, 28);
    const bool pair = comparing();
    help_.setText(pair ? "Select two presets, then press Play. Switch A/B at the same position "
                         "with matched RMS levels. Host recordings may capture previews."
                       : "Play through the host without loading a preset. Host recordings may "
                         "capture previews. Singing plays Row, Row, Row Your Boat. Stereo width "
                         "requires stereo output.",
                  juce::dontSendNotification);
    help_.setBounds(16, 36, getWidth() - 32, pair ? 40 : 68);
    mode_.setBounds(16, pair ? 78 : 112, 150, 30);
    effect_.setBounds(180, 112, getWidth() - 196, 30);
    preset_.setBounds(180, pair ? 116 : 112, getWidth() - 196, 30);
    other_.setBounds(180, 154, getWidth() - 196, 30);
    listenA_.setBounds(16, 116, 150, 30);
    listenB_.setBounds(16, 154, 150, 30);
    previous_.setBounds(380, 150, 108, 30);
    next_.setBounds(496, 150, 108, 30);
    voice_.setBounds(pair ? 180 : 16, pair ? 78 : 150, 150, 30);
    source_.setBounds(pair ? 344 : 180, pair ? 78 : 150, 180, 30);
    play_.setBounds(16, 194, 90, 30);
    stop_.setBounds(116, 194, 90, 30);
    processed_.setBounds(228, 194, 230, 30);
    levelLabel_.setBounds(16, 238, 110, 30);
    level_.setBounds(130, 238, getWidth() - 146, 30);
    status_.setBounds(16, 278, getWidth() - 32, 52);
    progressBar_.setBounds(16, 338, getWidth() - 32, 20);
    credits_.setBounds(16, 378, 180, 30);
    notices_.setBounds(16, 38, getWidth() - 32, 328);
}
void EffectPreviewPanel::timerCallback() {
    const auto state = service_.status();
    juce::String text;
    if (state.blocked)
        text = "Preview stopped: bypass, offline rendering or host recording.";
    else
        switch (state.state) {
        case darkvoice::PreviewState::Idle:
            text =
                comparing()
                    ? "Press Play to compare A and B. Your live sound stays unchanged."
                    : "Choose a sound and press Play. Previous and Next restart active playback.";
            break;
        case darkvoice::PreviewState::Preparing:
            text = "Preparing example...";
            break;
        case darkvoice::PreviewState::WaitingForAudio:
            text = juce::String::fromUTF8("Ready\xe2\x80\x94waiting for host audio");
            break;
        case darkvoice::PreviewState::Playing:
            text = "Playing example through host output";
            break;
        case darkvoice::PreviewState::Stopping:
            text = "Stopping...";
            break;
        case darkvoice::PreviewState::Unavailable:
            text = "Preview unavailable. Start host audio with a supported format.";
            break;
        case darkvoice::PreviewState::Error:
            text = state.error == darkvoice::PreviewError::StereoRequired
                       ? "This demonstration needs stereo output."
                       : "Example unavailable. Try another selection or restart host audio.";
            break;
        }
    const auto *definition = darkvoice::previewDefinition(
        static_cast<darkvoice::PreviewEffectId>(effect_.getSelectedId()));
    const bool stereoRequired = mode_.getSelectedId() == 2 && definition &&
                                definition->stereoDemonstration && state.format.channels != 2;
    if (state.prepared && stereoRequired)
        text = "Stereo output required for this demonstration.";
    const bool same = comparing() && preset_.getSelectedId() == other_.getSelectedId();
    if (same)
        text = "Choose a different preset for A or B.";
    status_.setText(text, juce::dontSendNotification);
    progress_ =
        state.state == darkvoice::PreviewState::Preparing
            ? static_cast<double>(state.progress) / 100.0
        : (state.state == darkvoice::PreviewState::Playing ||
           state.state == darkvoice::PreviewState::Stopping) &&
                state.totalFrames
            ? static_cast<double>(state.positionFrames) / static_cast<double>(state.totalFrames)
            : 0;
    play_.setEnabled(state.prepared && !same && !stereoRequired &&
                     (mode_.getSelectedId() != 1 || preset_.getSelectedId() > 0));
}
