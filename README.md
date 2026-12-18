# EchoVerb — Windows x64 VST3 builder

This project builds **EchoVerb.vst3** for Windows 10/11 x64. It combines stereo reverb and delay and includes a custom dark teal/violet interface.

## You do not need to install a compiler or JUCE locally

The included GitHub Actions workflow downloads JUCE and compiles the plugin on a hosted Windows machine.

### Build steps
1. Sign in to GitHub and create a **new empty repository** (for example `EchoVerb`).
2. Extract this ZIP and upload all its contents to the repository. Make sure `.github/workflows/build-windows-vst3.yml` is included. GitHub may hide the `.github` folder in some file pickers; enable hidden files or upload using GitHub's web upload page.
3. Open the repository's **Actions** tab.
4. Select **Build EchoVerb VST3 (Windows x64)** and click **Run workflow**. (A push to `main` or `master` also starts a build automatically.)
5. When the run finishes successfully, open the run and download the artifact named **EchoVerb-Windows-x64-VST3**.
6. Extract the downloaded artifact. It contains the `EchoVerb.vst3` plugin bundle.
7. Copy `EchoVerb.vst3` to `C:\Program Files\Common Files\VST3`.
8. In FL Studio 20, open **Options → Manage plugins** and scan for plugins.

## Important VST3 detail
On Windows, a `.vst3` is normally a **folder bundle** with the `.vst3` extension, not one standalone DLL file. Copy the entire `EchoVerb.vst3` folder; do not copy only the binary inside `Contents`.

## Current controls
Reverb Mix, Room Size, Decay (controls the room-size character in this initial DSP version), Damping, Delay Mix, Delay Time, Feedback, Ping Pong, Stereo Width, Output.

## Notes
- The source project and workflow are provided; no compiled plugin is included in this ZIP because this environment cannot run the Windows x64 compiler. The GitHub Actions workflow performs that build.
- GitHub account and internet access are required for the hosted build. No payment is required for ordinary public-repository GitHub Actions use within current free allowances.
- Test at low monitor volume first, especially with high feedback settings.
