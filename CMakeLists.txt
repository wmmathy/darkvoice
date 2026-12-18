cmake_minimum_required(VERSION 3.24)
project(DarkVoiceStudio VERSION 0.1.0 LANGUAGES C CXX)

option(DARKVOICE_ENABLE_SANITIZERS "Enable address and undefined behavior sanitizers" OFF)
option(DARKVOICE_BUILD_PRODUCTS "Build JUCE Vocal, Master and Studio products" OFF)
set(DARKVOICE_JUCE_SOURCE_DIR "" CACHE PATH "Existing JUCE 8.0.6 checkout (otherwise fetch pinned source)")

add_library(darkvoice_core INTERFACE)
add_library(DarkVoice::Core ALIAS darkvoice_core)
target_compile_features(darkvoice_core INTERFACE cxx_std_20)
target_include_directories(darkvoice_core INTERFACE
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>")

add_library(darkvoice_engine STATIC src/AudioEngine.cpp src/ToneEffects.cpp src/PitchDetector.cpp src/NoiseGate.cpp src/DeEsser.cpp src/ModulationEffects.cpp src/Flanger.cpp src/VocalLimiter.cpp src/StereoDelay.cpp src/Doubler.cpp src/SpaceReverb.cpp src/Colour.cpp src/BandlimitedColour.cpp src/HarmonicCharacter.cpp src/VoiceSculptor.cpp src/Breathiness.cpp src/EffectPreview.cpp src/EffectPreviewPlayer.cpp src/Transducer.cpp)
add_library(DarkVoice::Engine ALIAS darkvoice_engine)
target_link_libraries(darkvoice_engine PUBLIC DarkVoice::Core)
set_target_properties(darkvoice_engine PROPERTIES POSITION_INDEPENDENT_CODE ON CXX_EXTENSIONS OFF)

function(darkvoice_strict_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endfunction()
darkvoice_strict_warnings(darkvoice_engine)

include(CTest)
if(DARKVOICE_ENABLE_SANITIZERS)
    if(NOT BUILD_TESTING)
        message(FATAL_ERROR "DARKVOICE_ENABLE_SANITIZERS requires BUILD_TESTING=ON")
    endif()
    if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang" OR MSVC)
        message(FATAL_ERROR "Sanitizers require a GCC or Clang compatible toolchain")
    endif()
    # Propagate instrumentation and runtime linkage to every engine consumer.
    # Retain Debug assertions and symbols while avoiding unoptimized per-tap
    # overhead in the expanded instrumented DSP suites. All cases stay enabled.
    target_compile_options(darkvoice_engine PUBLIC
        -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(darkvoice_engine PUBLIC
        -fsanitize=address,undefined -fno-omit-frame-pointer)
endif()

if(BUILD_TESTING)
    add_executable(darkvoice_transducer_tests tests/transducer_tests.cpp)
    target_link_libraries(darkvoice_transducer_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_transducer_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_transducer_tests)
    add_test(NAME effects.transducer COMMAND darkvoice_transducer_tests)
    set_tests_properties(effects.transducer PROPERTIES TIMEOUT 120)
    find_package(Threads REQUIRED)
    foreach(component IN ITEMS effect_preview effect_preview_player)
        add_executable(darkvoice_${component}_tests tests/${component}_tests.cpp)
        target_link_libraries(darkvoice_${component}_tests PRIVATE DarkVoice::Engine Threads::Threads)
        set_target_properties(darkvoice_${component}_tests PROPERTIES CXX_EXTENSIONS OFF)
        darkvoice_strict_warnings(darkvoice_${component}_tests)
        add_test(NAME preview.${component} COMMAND darkvoice_${component}_tests)
        # Full-chain examples include prepared 16x nonlinear processing. This
        # bounds instrumented/Debug suite runtime, not an audio callback deadline.
        set_tests_properties(preview.${component} PROPERTIES TIMEOUT 600)
    endforeach()
    add_executable(darkvoice_breathiness_tests tests/breathiness_tests.cpp)
    target_link_libraries(darkvoice_breathiness_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_breathiness_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_breathiness_tests)
    add_test(NAME sculptor.breathiness COMMAND darkvoice_breathiness_tests)
    set_tests_properties(sculptor.breathiness PROPERTIES TIMEOUT 60)

    add_executable(darkvoice_voice_sculptor_tests tests/voice_sculptor_tests.cpp)
    target_link_libraries(darkvoice_voice_sculptor_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_voice_sculptor_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_voice_sculptor_tests)
    add_test(NAME sculptor.tone COMMAND darkvoice_voice_sculptor_tests)
    set_tests_properties(sculptor.tone PROPERTIES TIMEOUT 60)

    add_executable(darkvoice_harmonic_character_tests tests/harmonic_character_tests.cpp)
    target_link_libraries(darkvoice_harmonic_character_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_harmonic_character_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_harmonic_character_tests)
    foreach(quality live studio offline)
        if(CMAKE_BUILD_TYPE STREQUAL "Release" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
            add_test(NAME sculptor.character.core.${quality} COMMAND darkvoice_harmonic_character_tests --core --quality ${quality})
            set_tests_properties(sculptor.character.core.${quality} PROPERTIES TIMEOUT 900)
        else()
            add_test(NAME sculptor.character.safety.${quality} COMMAND darkvoice_harmonic_character_tests --safety --quality ${quality})
            set_tests_properties(sculptor.character.safety.${quality} PROPERTIES TIMEOUT 900)
        endif()
    endforeach()

    add_executable(darkvoice_bandlimited_colour_tests tests/bandlimited_colour_tests.cpp)
    target_link_libraries(darkvoice_bandlimited_colour_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_bandlimited_colour_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_bandlimited_colour_tests)
    foreach(quality live studio offline)
        if(CMAKE_BUILD_TYPE STREQUAL "Release" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
            add_test(NAME effects.bandlimited_colour.core.${quality} COMMAND darkvoice_bandlimited_colour_tests --core ${quality})
            set_tests_properties(effects.bandlimited_colour.core.${quality} PROPERTIES TIMEOUT 900)
        else()
            add_test(NAME effects.bandlimited_colour.safety.${quality} COMMAND darkvoice_bandlimited_colour_tests --safety ${quality})
            set_tests_properties(effects.bandlimited_colour.safety.${quality} PROPERTIES TIMEOUT 300)
        endif()
    endforeach()

    add_executable(darkvoice_colour_tests tests/colour_tests.cpp)
    target_link_libraries(darkvoice_colour_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_colour_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_colour_tests)
    add_test(NAME effects.colour COMMAND darkvoice_colour_tests)
    set_tests_properties(effects.colour PROPERTIES TIMEOUT 180)

    add_executable(darkvoice_space_reverb_tests tests/space_reverb_tests.cpp)
    target_link_libraries(darkvoice_space_reverb_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_space_reverb_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_space_reverb_tests)
    add_test(NAME effects.space_reverb COMMAND darkvoice_space_reverb_tests)
    set_tests_properties(effects.space_reverb PROPERTIES TIMEOUT 180)

    add_executable(darkvoice_doubler_tests tests/doubler_tests.cpp)
    target_link_libraries(darkvoice_doubler_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_doubler_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_doubler_tests)
    add_test(NAME effects.doubler COMMAND darkvoice_doubler_tests)
    set_tests_properties(effects.doubler PROPERTIES TIMEOUT 90)

    add_executable(darkvoice_stereo_delay_tests tests/stereo_delay_tests.cpp)
    target_link_libraries(darkvoice_stereo_delay_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_stereo_delay_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_stereo_delay_tests)
    add_test(NAME effects.stereo_delay COMMAND darkvoice_stereo_delay_tests)
    set_tests_properties(effects.stereo_delay PROPERTIES TIMEOUT 90)

    add_executable(darkvoice_limiter_tests tests/limiter_tests.cpp)
    target_link_libraries(darkvoice_limiter_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_limiter_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_limiter_tests)
    add_test(NAME dynamics.limiter COMMAND darkvoice_limiter_tests)
    set_tests_properties(dynamics.limiter PROPERTIES TIMEOUT 60)

    add_executable(darkvoice_flanger_tests tests/flanger_tests.cpp)
    target_link_libraries(darkvoice_flanger_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_flanger_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_flanger_tests)
    add_test(NAME effects.flanger COMMAND darkvoice_flanger_tests)
    set_tests_properties(effects.flanger PROPERTIES TIMEOUT 60)

    add_executable(darkvoice_core_tests tests/core_tests.cpp)
    target_link_libraries(darkvoice_core_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_core_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_core_tests)
    foreach(suite IN ITEMS lifecycle gain buffers realtime render)
        add_test(NAME core.${suite} COMMAND darkvoice_core_tests ${suite})
        set_tests_properties(core.${suite} PROPERTIES TIMEOUT 30)
    endforeach()

    add_executable(darkvoice_engine_tests tests/engine_tests.cpp)
    target_link_libraries(darkvoice_engine_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_engine_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_engine_tests)
    add_test(NAME engine.regression COMMAND darkvoice_engine_tests)
    # Parallel Character and Transducer retain 132 independent composed routes
    # plus expanded warmed-state checks (44,108 assertions). The instrumented
    # suite exceeded 600 seconds. This is a test runtime budget, not a callback
    # deadline; every numerical, allocation and lifecycle case stays enabled.
    set_tests_properties(engine.regression PROPERTIES TIMEOUT 1200)

    add_executable(darkvoice_effects_tests tests/effects_tests.cpp)
    target_link_libraries(darkvoice_effects_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_effects_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_effects_tests)
    add_test(NAME effects.regression COMMAND darkvoice_effects_tests)
    set_tests_properties(effects.regression PROPERTIES TIMEOUT 60)

    add_executable(darkvoice_gate_tests tests/gate_tests.cpp)
    target_link_libraries(darkvoice_gate_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_gate_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_gate_tests)
    add_test(NAME dynamics.gate COMMAND darkvoice_gate_tests)
    set_tests_properties(dynamics.gate PROPERTIES TIMEOUT 60)

    add_executable(darkvoice_deesser_tests tests/deesser_tests.cpp)
    target_link_libraries(darkvoice_deesser_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_deesser_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_deesser_tests)
    add_test(NAME dynamics.deesser COMMAND darkvoice_deesser_tests)
    set_tests_properties(dynamics.deesser PROPERTIES TIMEOUT 60)

    add_executable(darkvoice_modulation_tests tests/modulation_tests.cpp)
    target_link_libraries(darkvoice_modulation_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_modulation_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_modulation_tests)
    add_test(NAME effects.modulation COMMAND darkvoice_modulation_tests)
    set_tests_properties(effects.modulation PROPERTIES TIMEOUT 60)

    add_executable(darkvoice_pitch_tests tests/pitch_tests.cpp)
    target_link_libraries(darkvoice_pitch_tests PRIVATE DarkVoice::Engine)
    set_target_properties(darkvoice_pitch_tests PROPERTIES CXX_EXTENSIONS OFF)
    darkvoice_strict_warnings(darkvoice_pitch_tests)
    add_test(NAME pitch.analysis COMMAND darkvoice_pitch_tests)
    set_tests_properties(pitch.analysis PROPERTIES TIMEOUT 60)
endif()

if(DARKVOICE_BUILD_PRODUCTS)
    # JUCE is AGPLv3/commercial dual-licensed; this project uses its AGPL route.
    # VST3 sources are the open-source SDK included in this exact JUCE revision.
    set(JUCE_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(JUCE_BUILD_EXTRAS OFF CACHE BOOL "" FORCE)
    if(DARKVOICE_JUCE_SOURCE_DIR)
        get_filename_component(darkvoice_juce_dir "${DARKVOICE_JUCE_SOURCE_DIR}" ABSOLUTE)
        if(NOT EXISTS "${darkvoice_juce_dir}/CMakeLists.txt")
            message(FATAL_ERROR "DARKVOICE_JUCE_SOURCE_DIR must point to a JUCE source checkout")
        endif()
        add_subdirectory("${darkvoice_juce_dir}" "${CMAKE_BINARY_DIR}/juce" EXCLUDE_FROM_ALL)
    else()
        include(FetchContent)
        FetchContent_Declare(juce
            GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
            GIT_TAG 51a8a6d7aeae7326956d747737ccf1575e61e209
            GIT_SHALLOW FALSE)
        FetchContent_MakeAvailable(juce)
        set(darkvoice_juce_dir "${juce_SOURCE_DIR}")
    endif()
    get_directory_property(darkvoice_juce_version DIRECTORY "${darkvoice_juce_dir}" DEFINITION JUCE_VERSION)
    if(NOT darkvoice_juce_version VERSION_EQUAL "8.0.6")
        message(FATAL_ERROR "DarkVoice requires JUCE 8.0.6; got ${darkvoice_juce_version}")
    endif()

    juce_add_binary_data(DarkVoicePreviewAssets
        HEADER_NAME DarkVoicePreviewAssets.h NAMESPACE DarkVoicePreviewAssets
        SOURCES resources/preview/male_speech.wav resources/preview/female_speech.wav
            resources/preview/male_singing.wav resources/preview/female_singing.wav
            resources/preview/CREDITS.md resources/preview/licenses/CMU_ARCTIC_COPYING.txt
            resources/preview/licenses/VOCALSET_ATTRIBUTION.md
            resources/preview/licenses/VOCALSET_LICENSE.txt)

    set(darkvoice_plugin_formats VST3)
    if(APPLE)
        list(APPEND darkvoice_plugin_formats AU)
    endif()

    function(darkvoice_product target product code mastering)
        set(darkvoice_permission_args)
        if("Standalone" IN_LIST ARGN)
            list(APPEND darkvoice_permission_args
                MICROPHONE_PERMISSION_ENABLED TRUE
                MICROPHONE_PERMISSION_TEXT "DarkVoice Studio uses microphone input for local vocal monitoring and analysis.")
        endif()
        juce_add_plugin(${target}
            ${darkvoice_permission_args}
            COMPANY_NAME "DarkVoice"
            BUNDLE_ID "studio.darkvoice.${target}"
            PLUGIN_MANUFACTURER_CODE Dkvc
            PLUGIN_CODE ${code}
            PRODUCT_NAME "${product}"
            DESCRIPTION "${product} development build"
            FORMATS ${ARGN}
            IS_SYNTH FALSE
            NEEDS_MIDI_INPUT FALSE
            NEEDS_MIDI_OUTPUT FALSE
            IS_MIDI_EFFECT FALSE
            EDITOR_WANTS_KEYBOARD_FOCUS FALSE
            COPY_PLUGIN_AFTER_BUILD FALSE
            VST3_CATEGORIES Fx
            AU_MAIN_TYPE kAudioUnitType_Effect)
        target_sources(${target} PRIVATE src/PluginProcessor.cpp src/PluginEditor.cpp src/PresetBank.cpp src/DryPitchAnalyzer.cpp src/EffectPreviewService.cpp src/EffectPreviewPanel.cpp)
        target_include_directories(${target} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
        target_link_libraries(${target} PRIVATE DarkVoice::Engine DarkVoicePreviewAssets juce::juce_audio_utils
            juce::juce_recommended_config_flags)
        target_compile_features(${target} PRIVATE cxx_std_20)
        target_compile_definitions(${target} PUBLIC
            DARKVOICE_MASTER=${mastering}
            JUCE_WEB_BROWSER=0
            JUCE_USE_CURL=0
            JUCE_VST3_CAN_REPLACE_VST2=0)
        juce_generate_juce_header(${target})
    endfunction()

    darkvoice_product(DarkVoiceVocal "DarkVoice Vocal" Dvvc 0 ${darkvoice_plugin_formats})
    darkvoice_product(DarkVoiceMaster "DarkVoice Master" Dvms 1 ${darkvoice_plugin_formats})
    darkvoice_product(DarkVoiceStudio "DarkVoice Studio" Dvst 0 Standalone)

    if(BUILD_TESTING)
        add_executable(darkvoice_effect_preview_service_tests tests/effect_preview_service_tests.cpp)
        target_link_libraries(darkvoice_effect_preview_service_tests PRIVATE DarkVoiceVocal)
        target_include_directories(darkvoice_effect_preview_service_tests PRIVATE
            "${darkvoice_juce_dir}/modules" "${CMAKE_CURRENT_SOURCE_DIR}/include")
        target_compile_features(darkvoice_effect_preview_service_tests PRIVATE cxx_std_20)
        target_compile_definitions(darkvoice_effect_preview_service_tests PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1)
        add_test(NAME preview.service COMMAND darkvoice_effect_preview_service_tests)
        set_tests_properties(preview.service PROPERTIES TIMEOUT 180
            FAIL_REGULAR_EXPRESSION "JUCE Assertion failure;Leaked objects detected")
        add_executable(darkvoice_plugin_tests tests/plugin_tests.cpp)
        # Reuse Vocal's shared-code archive instead of compiling JUCE modules again.
        target_link_libraries(darkvoice_plugin_tests PRIVATE DarkVoiceVocal)
        if(MSVC)
            # Five concurrent test processors each embed over 192 KiB of analysis
            # buffers. Match an 8 MiB test stack without changing any product.
            target_link_options(darkvoice_plugin_tests PRIVATE /STACK:8388608)
        endif()
        target_include_directories(darkvoice_plugin_tests PRIVATE
            "${darkvoice_juce_dir}/modules" "${CMAKE_CURRENT_SOURCE_DIR}/include")
        target_compile_features(darkvoice_plugin_tests PRIVATE cxx_std_20)
        target_compile_definitions(darkvoice_plugin_tests PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1)
        add_executable(darkvoice_preset_tests tests/preset_tests.cpp)
        target_link_libraries(darkvoice_preset_tests PRIVATE DarkVoiceVocal)
        target_include_directories(darkvoice_preset_tests PRIVATE
            "${darkvoice_juce_dir}/modules" "${CMAKE_CURRENT_SOURCE_DIR}/include")
        target_compile_features(darkvoice_preset_tests PRIVATE cxx_std_20)
        target_compile_definitions(darkvoice_preset_tests PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1)
        add_executable(darkvoice_analysis_worker_tests tests/analysis_worker_tests.cpp)
        target_link_libraries(darkvoice_analysis_worker_tests PRIVATE DarkVoiceVocal)
        target_include_directories(darkvoice_analysis_worker_tests PRIVATE
            "${darkvoice_juce_dir}/modules" "${CMAKE_CURRENT_SOURCE_DIR}/include")
        target_compile_features(darkvoice_analysis_worker_tests PRIVATE cxx_std_20)
        target_compile_definitions(darkvoice_analysis_worker_tests PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1)
        add_test(NAME analysis.worker COMMAND darkvoice_analysis_worker_tests)
        set_tests_properties(analysis.worker PROPERTIES TIMEOUT 30
            FAIL_REGULAR_EXPRESSION "JUCE Assertion failure;Leaked objects detected")
        add_test(NAME presets.persistence COMMAND darkvoice_preset_tests)
        set_tests_properties(presets.persistence PROPERTIES TIMEOUT 60
            FAIL_REGULAR_EXPRESSION "JUCE Assertion failure;Leaked objects detected")
        # Explicit display-backed smoke target, run under Xvfb or a desktop.
        # Not registered in headless CTest; it requires a window-system session.
        add_executable(darkvoice_gui_smoke tests/gui_smoke.cpp)
        target_link_libraries(darkvoice_gui_smoke PRIVATE DarkVoiceVocal)
        target_include_directories(darkvoice_gui_smoke PRIVATE
            "${darkvoice_juce_dir}/modules" "${CMAKE_CURRENT_SOURCE_DIR}/include")
        target_compile_features(darkvoice_gui_smoke PRIVATE cxx_std_20)
        target_compile_definitions(darkvoice_gui_smoke PRIVATE JUCE_GLOBAL_MODULE_SETTINGS_INCLUDED=1)
        add_test(NAME plugin.state_and_audio COMMAND darkvoice_plugin_tests)
        # Continuous 16x Colour processing plus the expanded alignment/audio fixtures
        # measured 70s in an isolated cloud Debug run. This is a test runtime
        # budget, not a real-time performance requirement or a numerical waiver.
        set_tests_properties(plugin.state_and_audio PROPERTIES TIMEOUT 180
            FAIL_REGULAR_EXPRESSION "JUCE Assertion failure;Leaked objects detected")
    endif()
endif()
