## Performance

Better Enums has a basic performance test. It doesn't try to be very accurate
&mdash; it just stress-tests the supported compilers to get a rough idea of how
long it takes to compile Better Enums.

The files compared in the test are as follows:

  - [One file]($repo/blob/$ref/test/performance/4-declare_enums.cc) includes
    `enum.h` and declares 647 constants across 36 Better Enums.
  - The [other file]($repo/blob/$ref/test/performance/5-iostream.cc) *only*
    includes `iostream` and does nothing with it.

The argument is that if compiling a bunch of Better Enums is faster, or about as
fast as, including a single standard header such as `iostream`, then Better
Enums is fast enough for general use.

Results are given for select compilers and
[configurations](${prefix}CompilerSupport.html#CompileTimeReflectionConfigurations)
as ratios of how long it took to compile the Better Enums file to how long it
took to compile the `iostream` file. The less the ratio, the better. Ratios less
than 1 mean the enums compiled faster, and ratios greater than 1 mean `iostream`
compiled faster.

  - clang 23.1, fast `constexpr`: 1.84
  - clang 23.1, full `constexpr`: 4.51
  - gcc 11.3, fast `constexpr`: 2.34
  - gcc 11.3, full `constexpr`: 4.04
  - VC2015RC, $cxx98: 1.18

The times to merely include `enum.h` vary widely by compiler, with clang being
by far the fastest. The ratios to `iostream` are given below.

  - clang 23.1: 0.70
  - gcc 11.3: 0.72
  - VC2015RC: 0.82

On my test machines, clang processed the file in 293ms, gcc took 198ms, and
VC2015 took 820ms. The first two are comparable to each other, but VC2015 runs
on a different machine.

%% description = Better Enums compilation speed and performance testing results.
