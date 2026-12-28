Run `sh libretro/tests/open.sh /tmp/retro68-open-test` with a host C compiler.
The test compiles the actual `syscalls.c` with File Manager doubles, exercising
both pathname-conversion paths and Newlib errno access forms. Existing-file
sentinels, successful creation, create failures, nonexclusive opens/truncation
and the HOpen fallback are checked by behavior.

An optional second argument selects a baseline `syscalls.c` for demonstrating
the regression. These host checks do not establish guest filesystem behavior.
