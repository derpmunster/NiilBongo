# NiilBongo

A free drum and percussion synth for Windows and macOS: a native FL Studio plugin, a VST3 and a standalone Windows app. Every sound is synthesized while you play, with no recordings.

Downloads, the user's guide and a video are on its page: **[eetusalin.fi/projects/niilbongo](https://eetusalin.fi/projects/niilbongo/)**

## Building

```
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

This needs CMake 3.20 and Visual Studio on Windows or Xcode on a Mac. The FL Studio and VST3 SDKs are fetched and are not part of this repository. The finished files are in `build/out-niilbongo`. On Linux the plugins are cross-compiled another way: [dev/playbooks/build-test.md](dev/playbooks/build-test.md).

[CLAUDE.md](CLAUDE.md) says where everything is, for people and for AI agents. NiilBongo was built in [TapparSAW](https://github.com/derpmunster/TapparSAW)'s repository until version 1.6.0.

## License

MIT, see [LICENSE](LICENSE). Credits: [niilbongo/CREDITS.md](niilbongo/CREDITS.md).
