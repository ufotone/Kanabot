# Build

The source includes the 104-phoneme LPC parameter bank. Building does not require the original WAV recordings.

Use the KORG logue SDK drumlogue toolchain. Keep common/ and kanabot/ adjacent, enter kanabot/, then run make and make install.

The binary is written to kanabot/kanabot.drmlgunit.

With the Docker image used for this release, run the following from the repository root.

    $repoPath = (Resolve-Path .).Path
    docker run --rm --user 0 -v "${repoPath}:/workspace" --entrypoint /bin/bash xiashj/logue-sdk:latest -lc 'set -e; source /app/drumlogue/environment; cd /workspace/kanabot; make; make install'

For the host checks, compile common/_unit_base.c and kanabot/header.c as C, then link them with kanabot/unit.cc and each test as C++. Add common/ and kanabot/ to the include paths.

tests/smoke.cc checks all 104 kana, MIDI/knob equivalence, output bounds and completion. tests/rise_test.cc also checks all 104 kana at every RISE value. Its optional raw-audio output is written to /workspace/kanabot-rise.raw.

The SDK-derived common files and Makefile retain KORG's BSD license. See THIRD_PARTY_NOTICES.txt.
