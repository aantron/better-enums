## Extending limits

The `BETTER_ENUM` macro makes heavy use of the preprocessor, and some of the
internal macros have size limits on the number of constants you can declare. If you run into this, you can extend the limit by following the instructions on
this page.

The default limit is 112 constants in an enum. To extend:

  1. Pick your desired limit. I will use 512 constants as an example.
  2. Get `make_macros.py` from your copy of the full Better Enums distribution
     or from <a href="https://raw.githubusercontent.com/aantron/better-enums/master/script/make_macros.py" download>GitHub</a>.
  3. You will run this script to generate a header file containing some
     replacement macros for `enum.h` to use. Pick a name for this file and a
     location somewhere in your include path. I will assume that this file is
     `common/enum_macros.h` in your project.
  4. Run `python make_macros.py 512 > common/enum_macros.h`.
  5. Define `BETTER_ENUMS_MACRO_FILE <common/enum_macros.h>` before including
     `enum.h`. This is typically done by supplying extra flags to the compiler
     on the command line:

     - For g++ and clang++, `-DBETTER_ENUMS_MACRO_FILE='<common/enum_macros.h>'`
     - For VC++, `\DBETTER_ENUMS_MACRO_FILE='<common/enum_macros.h>'`
     - With CMake, you may need something like
       `add_definitions(-DBETTER_ENUMS_MACRO_FILE="$${CMAKE_SOURCE_DIR}/src/enum-macros.h")`

     You can also create a new header file that defines this macro, and then
     includes `enum.h`. Then, include your new file everywhere where you would
     otherwise include `enum.h`:

     ~~~comment
     <em>#pragma once

     #define BETTER_ENUMS_MACRO_FILE <common/enum_macros.h>
     #include <enum.h></em>
     ~~~

  6. Enjoy the looser limit!
  7. You don't need `make_macros.py` anymore. It's not part of your build
     process and you can delete it.

---

The default limit is set to 112 enumerands for compatibility with old versions
of MSVC. These are [documented][vc] as supporting 127 enumerands, and testing
shows a similar macro expansion depth limit. Better Enums needs a few layers of
macro expansion more than the count of enumerands, and 112 gives the right
amount of headroom.

[vc]: https://msdn.microsoft.com/en-us/library/ft39hh4x.aspx

---

On MSVC, generating a macro file with more constants will not, on its own,
allow you to declare larger enums, because of the compiler limit. On modern
MSVC, you can bypass this by using the conforming preprocessor, by passing
`/Zc:preprocessor`.

If you have to support older versions of MSVC, you can use gcc's preprocessor
to preprocess your enum, and include the output in your project. Create a new
C++ source file, define `BETTER_ENUMS_MACRO_FILE` with your limits header file,
include `enum.h`, and declare your enum. Then preprocess it using `g++ -E`. The
full output will contain much more than just the enum, as the preprocessor will
include headers. Extract just the expanded enum in your project. You may also
need to be careful with the feature detection macros in `enum.h`, as they will
be expanded according to the preprocessor macros defined by g++ rather than
MSVC.

%% description =
How to extend limits imposed by internal macros in Better Enums.
