# DarkVoice Studio • Windows x64 unsigned beta

Download the workflow artifact and extract it. In PowerShell, from the extracted folder, run

    $expected = (Get-Content SHA256SUMS.txt).Split(' ')[0]
    (Get-FileHash .\DarkVoice-x64.zip -Algorithm SHA256).Hash -eq $expected

Proceed only if True and you trust the originating workflow and revision. The checksum detects corruption, not publisher identity. Extract DarkVoice-x64.zip. Use 64-bit Windows 10/11 with the Microsoft Visual C++ 2015–2022 x64 runtime. These builds are unsigned. Respect Windows security policy.

* Launch DarkVoice Studio.exe. Start with headphones at low volume and input muted. Select an audio device in Settings. Enable microphone access only for live testing. Avoid speaker feedback.
* Close the DAW. Back up previous bundles. Copy the complete DarkVoice Vocal.vst3 and DarkVoice Master.vst3 folders to C:\Program Files\Common Files\VST3 (may require administrator rights). Rescan in a 64-bit VST3 host. Insert Vocal on a vocal track. Master is a development wrapper, with no automatic mastering claim.
* To roll back, close the apps, remove these copies, restore previous bundles and rescan. Keep user presets and work on copies of sessions.
* See REVISION.txt, LICENSE, DEPENDENCIES.md and preview credits. Corresponding source archives are included. Pitch display is analysis only. Pitch correction, formant shifting and harmony are unavailable.

## Compare sounds

Select a preset in the editor and click **Preview sound...**. Whole preset opens
on the selected sound. Pick Male or Female and press Play. Auto uses the full
sung verse for presets. Previous and Next restart an active example from the
beginning. Turn Processed off for the dry recording, then back on to compare
at the same position. Single effect keeps the 30 individual demonstrations.
Reopen the window to pick up saved or renamed presets. Use Load in the main
editor only when you want to apply the sound. Previews use the host output.

## Switch between two presets

Select Double Tracked Rock, open Preview sound, and switch Whole preset to
Compare A/B. The second slot defaults to Double Tracked Rock Wide. Select
Singing, press Play and wait for both renders. Click Listen A and Listen B
during the same verse. The player keeps its position. Both sides use the same
take and the louder render is attenuated to match the quieter one's RMS.
This affects previews only. Use Whole preset for normal gain and dry comparison.
If you imported the earlier Wide JSON, its user copy can coexist with the
factory version. Comparing those identical settings should sound the same.

## Manual test record

Record revision, Windows version, scaling, device, host/version, sample rate, buffer, steps and pass/fail/blocked per check. Stop playback on feedback or excessive levels.

- [ ] Launch and reopen Studio. Check device selection, input mute, bypass, meters and dry pitch with a steady note.
- [ ] At 100% and 125% scaling, resize, visit every tab, hover controls, type a value and check keyboard focus and readable units.
- [ ] Switch A/B mid-word on both voices. Check that the song continues and that closing the window leaves the live preset unchanged.
- [ ] Compare two factory presets and one saved user preset with the same singer. Check Previous, Next, dry comparison, stopping and the unchanged live preset.
- [ ] Play male and female speech and singing. Compare dry and processed examples including Telephone, Megaphone and Radio. Stop, close and reopen preview. Verify live controls, quality and preset stay unchanged.
- [ ] Sweep each effect mix from neutral and back. Check Character on both sides of zero, Colour, dynamics, EQ, modulation, delay and reverb. Listen for clicks, dropouts, clipped tails and level jumps.
- [ ] Save, rename, favorite, filter, export and reimport a scratch preset. Recall an older preset and compare values after restart.
- [ ] Scan both bundles, insert on mono and stereo tracks, automate bypass and mix, save and reopen the project. Verify automation, state and latency compensation after quality changes and audio restart.
- [ ] Repeat at 44.1, 48, 88.2 and 96 kHz with small and large buffers. Check silence, sustained playback and device changes. Record CPU spikes and any crashes.
