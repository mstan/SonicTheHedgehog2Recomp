# Sonic 2 on Android

Android uses the engine's recomp-ui launcher, touch controls and document
picker. This directory contains title metadata and the original app icons.
The former private SDL/Java launcher and build pipeline are replaced by the
engine's shared Android backend.

From a recursive checkout:

```sh
python segagenesisrecomp/tools/build_title.py --title . --platform android \
  --rom /path/to/original-sonic2.bin --prefix sonic2 \
  --target SonicTheHedgehog2Recomp --android-sdk "$ANDROID_HOME" \
  --build-dir /path/to/build/android-sonic2 --android-abi arm64-v8a --jobs 3
```

Use the original JUE REV01 cartridge (CRC32 7B905383). The app asks you to
select it once; no ROM is included. Quick builds use a separate `.qa` app ID.
Choose donor soundtracks or custom music on Mods; the app runs the title's
converters itself.

See the engine's [Android guide](../segagenesisrecomp/docs/ANDROID.md) for
prerequisites, caches, output paths, signing and optimized release packaging.
Device behavior requires its own review; APK build success is not a sound,
touch or import Pass.
