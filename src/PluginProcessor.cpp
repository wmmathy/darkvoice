#include "PluginProcessor.hpp"
#include "BooleanNumber.hpp"
#include "PluginEditor.hpp"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>

static_assert(std::atomic<float>::is_always_lock_free,
              "Real-time parameter and meter transport requires lock-free float atomics");

juce::AudioProcessorValueTreeState::ParameterLayout DarkVoiceProcessor::createParameters() {
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    for (std::size_t i = 0; i < darkvoice::parameterSchema.size(); ++i) {
        const auto &spec = darkvoice::parameterSchema[i];
        const int version = darkvoice::parameterVersion(i);
        if (spec.boolean)
            layout.add(std::make_unique<juce::AudioParameterBool>(
                juce::ParameterID{spec.id, version}, spec.name, spec.defaultValue != 0));
        else {
            auto range =
                juce::NormalisableRange<float>{spec.minimum, spec.maximum, spec.step, spec.skew};
            if (juce::String(spec.id) == "flangerFeedback" ||
                juce::String(spec.id) == "sculptBodyDb" ||
                juce::String(spec.id) == "sculptWarmthDb" ||
                juce::String(spec.id) == "sculptPresenceDb" ||
                juce::String(spec.id) == "sculptDepthDb" ||
                juce::String(spec.id) == "sculptResonanceDb" ||
                juce::String(spec.id) == "sculptCharacter") {
                // Anchor these signed controls at zero. Start-relative snapping and affine
                // conversion can leave a nonzero residual under fused multiply-add.
                range = juce::NormalisableRange<float>{
                    spec.minimum, spec.maximum,
                    [](float, float limit, float normalised) {
                        return static_cast<float>((2.0 * normalised - 1.0) * limit);
                    },
                    [](float, float limit, float value) {
                        return static_cast<float>(.5 + .5 * static_cast<double>(value) / limit);
                    },
                    [step = spec.step](float low, float high, float value) {
                        const auto snapped = static_cast<float>(
                            std::round(static_cast<double>(value) / step) * step);
                        return std::clamp(snapped, low, high);
                    }};
                range.interval = spec.step;
            }
            layout.add(std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID{spec.id, version}, spec.name, range, spec.defaultValue));
        }
    }
    return layout;
}
DarkVoiceProcessor::DarkVoiceProcessor(bool mastering)
    : AudioProcessor(BusesProperties()
                         .withInput("Input", juce::AudioChannelSet::stereo(), true)
                         .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "DarkVoiceState", createParameters()), mastering_(mastering) {
    for (std::size_t i = 0; i < darkvoice::parameterSchema.size(); ++i)
        raw_[i] = parameters.getRawParameterValue(darkvoice::parameterSchema[i].id);
    setLatencySamples(0);
}
const juce::String DarkVoiceProcessor::getName() const {
    if (mastering_)
        return "DarkVoice Master";
#ifdef JucePlugin_Name
    return JucePlugin_Name;
#else
    return "DarkVoice Vocal";
#endif
}
bool DarkVoiceProcessor::isBusesLayoutSupported(const BusesLayout &layout) const {
    const auto input = layout.getMainInputChannelSet();
    return input == layout.getMainOutputChannelSet() &&
           (input == juce::AudioChannelSet::mono() || input == juce::AudioChannelSet::stereo());
}
namespace {
template <typename Read> darkvoice::EngineParameters readSound(Read read, float tempo) {
    darkvoice::EngineParameters p;
    p.inputDb = read(0);
    p.outputDb = read(1);
    p.highPassHz = read(2);
    p.drive = read(3);
    p.thresholdDb = read(4);
    p.ratio = read(5);
    p.mix = read(6);
    p.bypass = read(7) >= 0.5f;
    p.eqLowHz = read(8);
    p.eqLowGainDb = read(9);
    p.eqMidHz = read(10);
    p.eqMidGainDb = read(11);
    p.eqMidQ = read(12);
    p.eqHighHz = read(13);
    p.eqHighGainDb = read(14);
    p.delayMs = read(15);
    p.delayFeedback = read(16);
    p.delayMix = read(17);
    p.reverbSize = read(18);
    p.reverbDamping = read(19);
    p.reverbMix = read(20);
    p.gateThresholdDb = read(21);
    p.gateRatio = read(22);
    p.gateReleaseMs = read(23);
    p.deEssHz = read(24);
    p.deEssThresholdDb = read(25);
    p.deEssReductionDb = read(26);
    p.chorusRateHz = read(27);
    p.chorusDepthMs = read(28);
    p.chorusMix = read(29);
    p.stereoWidth = read(30);
    p.flangerRateHz = read(31);
    p.flangerDepthMs = read(32);
    p.flangerFeedback = read(33);
    p.flangerMix = read(34);
    p.limiterEnabled = read(35) >= 0.5f;
    p.limiterCeilingDb = read(36);
    p.limiterReleaseMs = read(37);
    const auto discrete = [](float value, int maximum) noexcept {
        return std::isfinite(value) && value >= 0 && value <= maximum && std::trunc(value) == value
                   ? static_cast<int>(value)
                   : -1;
    };
    p.stereoDelayMode = discrete(read(38), 2);
    p.stereoDelayMs = read(39);
    p.stereoDelayFeedback = read(40);
    p.stereoDelayMix = read(41);
    p.stereoDelaySync = read(42) >= .5f;
    p.stereoDelayBpm = read(43);
    p.stereoDelayDivision = discrete(read(44), 5);
    const auto actual = tempo;
    if (read(45) >= .5f && actual >= 20 && actual <= 300)
        p.stereoDelayBpm = actual;
    p.doublerSeparationMs = read(46);
    p.doublerVariationMs = read(47);
    p.doublerRateHz = read(48);
    p.doublerMix = read(49);
    p.spaceModel = discrete(read(50), 2);
    p.spaceDecay = read(51);
    p.spaceToneHz = read(52);
    p.spacePreDelayMs = read(53);
    p.spaceMix = read(54);
    p.colourModel = discrete(read(55), 1);
    p.colourDrive = read(56);
    p.colourToneHz = read(57);
    p.colourMix = read(58);
    p.sculptBodyDb = read(59);
    p.sculptWarmthDb = read(60);
    p.sculptPresenceDb = read(61);
    p.sculptBreathiness = read(62);
    p.sculptDepthDb = read(63);
    p.sculptResonanceDb = read(64);
    p.sculptCharacter = read(65);
    p.transducerModel = discrete(read(66), 2);
    p.transducerMix = read(67);
    return p;
}
} // namespace
darkvoice::EngineParameters DarkVoiceProcessor::snapshot() const noexcept {
    return readSound([this](std::size_t i) { return raw_[i]->load(std::memory_order_relaxed); },
                     hostTempoBpm());
}
darkvoice::EngineParameters
DarkVoiceProcessor::previewSound(const darkvoice::PresetValues &values) const {
    // PresetBank validates and migrates values before publishing them. Bypass is host-only.
    return readSound(
        [&values](std::size_t i) {
            const auto id = darkvoice::parameterSchema[i].id;
            return std::string_view(id) == "bypass" ? 0.f : values.at(id);
        },
        hostTempoBpm());
}
void DarkVoiceProcessor::prepareToPlay(double rate, int maxFrames) {
    preview_.release();
    hostRecording_ = false;
    hostTempoBpm_.store(0, std::memory_order_relaxed);
    maximumFrames_ = maxFrames > 0 ? static_cast<std::size_t>(maxFrames) : 0;
    const auto quality = requestedQualityMode();
    activeQuality_.store(-1, std::memory_order_relaxed);
    prepared_ = engine_.prepare(rate, maximumFrames_,
                                static_cast<std::size_t>(getTotalNumInputChannels()), quality);
    if (prepared_)
        activeQuality_.store(static_cast<int>(quality), std::memory_order_relaxed);
    if (prepared_) {
        (void)engine_.setParameters(snapshot());
        engine_.reset();
    }
    if (prepared_)
        (void)dryAnalysis_.prepare(rate);
    else
        dryAnalysis_.release();
    if (prepared_)
        (void)preview_.prepare(
            {rate, static_cast<std::size_t>(getTotalNumInputChannels()), maximumFrames_, quality});
    inputPeak_.store(0, std::memory_order_relaxed);
    outputPeak_.store(0, std::memory_order_relaxed);
    setLatencySamples(static_cast<int>(engine_.latencySamples()));
}
bool DarkVoiceProcessor::requestQualityMode(darkvoice::QualityMode mode) noexcept {
    if (!darkvoice::validQualityMode(mode))
        return false;
    requestedQuality_.store(static_cast<int>(mode), std::memory_order_relaxed);
    return true;
}
void DarkVoiceProcessor::releaseResources() {
    preview_.release();
    hostRecording_ = false;
    activeQuality_.store(-1, std::memory_order_relaxed);
    hostTempoBpm_.store(0, std::memory_order_relaxed);
    prepared_ = false;
    dryAnalysis_.release();
    engine_.release();
    setLatencySamples(0);
    inputPeak_.store(0, std::memory_order_relaxed);
    outputPeak_.store(0, std::memory_order_relaxed);
}
void DarkVoiceProcessor::updateHostTempo() noexcept {
    float tempo = 0;
    hostRecording_ = false;
    if (auto *playHead = getPlayHead())
        if (const auto position = playHead->getPosition()) {
            hostRecording_ = position->getIsRecording();
            if (const auto bpm = position->getBpm();
                bpm && std::isfinite(*bpm) && *bpm >= 20 && *bpm <= 300)
                tempo = static_cast<float>(*bpm);
        }
    hostTempoBpm_.store(tempo, std::memory_order_relaxed);
}
void DarkVoiceProcessor::processBlock(juce::AudioBuffer<float> &audio, juce::MidiBuffer &) {
    processAudio(audio, false);
}
void DarkVoiceProcessor::processBlockBypassed(juce::AudioBuffer<float> &audio, juce::MidiBuffer &) {
    processAudio(audio, true);
}
void DarkVoiceProcessor::processAudio(juce::AudioBuffer<float> &audio, bool forceBypass) {
    juce::ScopedNoDenormals noDenormals;
    if (!prepared_ || audio.getNumChannels() != getTotalNumInputChannels() ||
        audio.getNumChannels() < 1 || audio.getNumChannels() > 2) {
        audio.clear();
        inputPeak_.store(0, std::memory_order_relaxed);
        outputPeak_.store(0, std::memory_order_relaxed);
        return;
    }
    updateHostTempo();
    dryAnalysis_.push(audio);
    const auto sound = snapshot();
    (void)engine_.setParameters(sound);
    const bool previewBlocked = forceBypass || sound.bypass || isNonRealtime() || hostRecording_;
    float inPeak = 0, outPeak = 0;
    const auto frames = static_cast<std::size_t>(audio.getNumSamples());
    std::size_t offset = 0;
    while (offset < frames) {
        const auto count = std::min(maximumFrames_, frames - offset);
        std::array<float *, 2> channels{audio.getWritePointer(0) + offset, nullptr};
        if (audio.getNumChannels() == 2)
            channels[1] = audio.getWritePointer(1) + offset;
        const auto channelSpan =
            std::span<float *>(channels.data(), static_cast<std::size_t>(audio.getNumChannels()));
        if (!(forceBypass ? engine_.processBypassed(channelSpan, count)
                          : engine_.process(channelSpan, count))) {
            audio.clear();
            inPeak = outPeak = 0;
            break;
        }
        const auto meters = engine_.meters();
        inPeak = std::max(inPeak, meters.inputPeak);
        const auto preview = preview_.process(channelSpan, count, previewBlocked);
        outPeak = std::max(outPeak, preview.replaced ? preview.outputPeak : meters.outputPeak);
        offset += count;
    }
    inputPeak_.store(inPeak, std::memory_order_relaxed);
    outputPeak_.store(outPeak, std::memory_order_relaxed);
}
juce::AudioProcessorEditor *DarkVoiceProcessor::createEditor() {
    return new DarkVoiceEditor(*this);
}
void DarkVoiceProcessor::getStateInformation(juce::MemoryBlock &destination) {
    auto state = parameters.copyState();
    state.setProperty("schemaVersion", darkvoice::currentSchemaVersion, nullptr);
    state.setProperty("qualityMode", static_cast<int>(requestedQualityMode()), nullptr);
    // JUCE numeric var-to-String conversion follows the global C++ locale.
    // Serialize a canonical decimal representation without changing process locale.
    for (auto child : state) {
        std::ostringstream canonical;
        canonical.imbue(std::locale::classic());
        canonical << std::setprecision(std::numeric_limits<float>::max_digits10)
                  << static_cast<float>(child.getProperty("value"));
        child.setProperty("value", juce::String(canonical.str()), nullptr);
    }
    if (const auto xml = state.createXml())
        copyXmlToBinary(*xml, destination);
}
void DarkVoiceProcessor::setStateInformation(const void *data, int bytes) {
    if (data == nullptr || bytes <= 0 || bytes > 1024 * 1024)
        return;
    const auto xml = getXmlFromBinary(data, bytes);
    if (!xml || !xml->hasTagName("DarkVoiceState"))
        return;
    const auto version = xml->getStringAttribute("schemaVersion");
    if (version != "1" && version != "2" && version != "3" && version != "4" && version != "5" &&
        version != "6" && version != "7" && version != "8" && version != "9" && version != "10" &&
        version != "11" && version != "12" && version != "13" && version != "14" &&
        version != "15" && version != "16" && version != "17")
        return;
    auto quality = darkvoice::QualityMode::Live;
    if (version == "15" || version == "16" || version == "17") {
        const auto text = xml->getStringAttribute("qualityMode");
        if (text != "0" && text != "1" && text != "2")
            return;
        quality = static_cast<darkvoice::QualityMode>(text.getIntValue());
    }
    const auto count = darkvoice::parameterCountForVersion(version.getIntValue());
    const auto state = juce::ValueTree::fromXml(*xml);
    if (!state.isValid() || state.getNumChildren() != static_cast<int>(count))
        return;
    std::array<bool, darkvoice::parameterSchema.size()> seen{};
    std::array<float, darkvoice::parameterSchema.size()> values{};
    for (std::size_t i = 0; i < values.size(); ++i)
        values[i] = darkvoice::parameterSchema[i].defaultValue;
    for (int childIndex = 0; childIndex < state.getNumChildren(); ++childIndex) {
        const auto child = state.getChild(childIndex);
        if (!child.hasType("PARAM") || !child.hasProperty("id") || !child.hasProperty("value"))
            return;
        const auto id = child.getProperty("id").toString();
        std::size_t index = 0;
        while (index < count && id != darkvoice::parameterSchema[index].id)
            ++index;
        if (index == count || seen[index])
            return;
        const auto &spec = darkvoice::parameterSchema[index];
        const auto numberText = child.getProperty("value").toString().trim().toStdString();
        if (spec.boolean && !darkvoice::exactBooleanNumber(numberText))
            return;
        if ((id == "stereoDelayMode" && !darkvoice::exactSmallIntegerNumber(numberText, 2)) ||
            (id == "stereoDelayDivision" && !darkvoice::exactSmallIntegerNumber(numberText, 5)) ||
            (id == "spaceModel" && !darkvoice::exactSmallIntegerNumber(numberText, 2)) ||
            (id == "colourModel" && !darkvoice::exactSmallIntegerNumber(numberText, 1)) ||
            (id == "transducerModel" && !darkvoice::exactSmallIntegerNumber(numberText, 2)))
            return;
        std::istringstream parser(numberText);
        parser.imbue(std::locale::classic());
        float value = 0;
        parser >> std::noskipws >> value;
        if (!parser || parser.peek() != std::char_traits<char>::eof() || !std::isfinite(value) ||
            value < spec.minimum || value > spec.maximum ||
            (spec.boolean && value != 0 && value != 1))
            return;
        if ((id == "stereoDelayMode" || id == "stereoDelayDivision" || id == "spaceModel" ||
             id == "colourModel" || id == "transducerModel") &&
            std::trunc(value) != value)
            return;
        seen[index] = true;
        values[index] = value;
    }
    // Build canonical complete state only after the entire snapshot validates.
    juce::ValueTree migrated("DarkVoiceState");
    migrated.setProperty("schemaVersion", darkvoice::currentSchemaVersion, nullptr);
    for (std::size_t i = 0; i < values.size(); ++i) {
        juce::ValueTree child("PARAM");
        child.setProperty("id", darkvoice::parameterSchema[i].id, nullptr);
        child.setProperty("value", values[i], nullptr);
        migrated.addChild(child, -1, nullptr);
    }
    parameters.replaceState(migrated);
    requestedQuality_.store(static_cast<int>(quality), std::memory_order_relaxed);
}
darkvoice::PresetValues DarkVoiceProcessor::snapshotPresetValues() const {
    darkvoice::PresetValues values;
    for (std::size_t i = 0; i < darkvoice::parameterSchema.size(); ++i)
        if (juce::String(darkvoice::parameterSchema[i].id) != "bypass")
            values.emplace(darkvoice::parameterSchema[i].id,
                           raw_[i]->load(std::memory_order_relaxed));
    return values;
}
bool DarkVoiceProcessor::applyPreset(const darkvoice::PresetValues &values) {
    if (darkvoice::PresetBank::validate(values).failed())
        return false;
    for (const auto &spec : darkvoice::parameterSchema) {
        if (juce::String(spec.id) == "bypass")
            continue;
        auto *parameter = parameters.getParameter(spec.id);
        parameter->beginChangeGesture();
        parameter->setValueNotifyingHost(parameter->convertTo0to1(values.at(spec.id)));
        parameter->endChangeGesture();
    }
    return true;
}

juce::AudioProcessor *JUCE_CALLTYPE createPluginFilter() {
#if defined(DARKVOICE_MASTER) && DARKVOICE_MASTER
    return new DarkVoiceProcessor(true);
#else
    return new DarkVoiceProcessor(false);
#endif
}
