#include <iosfwd>
#include <stdexcept>
#include <string>
#include <cxxtest/TestSuite.h>
#include <enum.h>

#if (defined(__cplusplus) && __cplusplus >= 201703L) || \
    (defined(_MSVC_LANG) && _MSVC_LANG >= 201703L)
#   if defined(__has_include)
#       if __has_include(<string_view>)
#           include <string_view>
#           define BETTER_ENUMS_TEST_HAVE_STRING_VIEW
#       endif
#   else
#       include <string_view>
#       define BETTER_ENUMS_TEST_HAVE_STRING_VIEW
#   endif
#endif

#define static_assert_1(e)  static_assert(e, #e)

#ifdef BETTER_ENUMS_STRICT_CONVERSION
#   define STRICT 1
#else
#   define STRICT 0
#endif



BETTER_ENUM(Channel, short, Red, Green, Blue)
BETTER_ENUM(Depth, short, HighColor = 40, TrueColor = 20)
BETTER_ENUM(Compression, short, None, Huffman, Default = Huffman)
BETTER_ENUM(Boolean, bool, TrueValue = true, FalseValue = false)
#if defined(BETTER_ENUMS_HAVE_CONSTEXPR) || defined(_MSC_VER)
#define BETTER_ENUMS_TEST_TRAILING_COMMA
BETTER_ENUM(TrailingComma, short, First, Second = 7,)
#endif



namespace test {

BETTER_ENUM(Namespaced, short, One, Two)

// For testing overload resolution in the variants of _from_string and _is_valid
// that accept string-like types (like std::string, std::string_view). enum.h
// accepts these through template parameters to avoid depending on <string> or
// <string_view> (especially since the latter is C++17-only). This introduces
// potential problems with overload resolution, as, as written, the template
// overloads accept too broad a set of types. enum.h uses SFINAE to narrow those
// sets, but this needs to be tested. In particular, we want to make sure that
// types that previously resolved to the existing overloads through implicit
// conversions do not accidentally start resolving to the template ones. The
// template overloads impose the additional requirement that these types have
// .size and .data members.
struct ConstConvertibleString {
    typedef char value_type;
    ConstConvertibleString(const char *value) : _value(value) { }
    operator const char*() const { return _value; }
    const char *_value;
};

struct NonConstConvertibleString {
    typedef char value_type;
    NonConstConvertibleString(const char *value) : _value(value) { }
    operator const char*() { return _value; }
    const char *_value;
};

struct ChannelIntegralId {
    typedef char value_type;
    ChannelIntegralId(::Channel::_integral value) : _value(value) { }
    operator ::Channel::_integral() const { return _value; }
    ::Channel::_integral _value;
};

struct NonConstChannelIntegralId {
    typedef char value_type;
    NonConstChannelIntegralId(::Channel::_integral value) : _value(value) { }
    operator ::Channel::_integral() { return _value; }
    ::Channel::_integral _value;
};

}



// Using BETTER_ENUMS_HAVE_CONSTEXPR as a proxy for C++11 support. This should
// be changed to be more precise in the future.
#ifdef BETTER_ENUMS_HAVE_CONSTEXPR

BETTER_ENUMS_DECLARE_STD_HASH(Channel)

#include <type_traits>
#include <functional>

// Type properties.
static_assert_1(std::is_class<Channel>());
static_assert_1(std::is_standard_layout<Channel>());

constexpr Channel constexpr_channel = Channel::_from_integral(0);
static_assert_1(constexpr_channel._to_integral() == 0);
static_assert_1(Channel::_from_integral(0) == Channel::Red);



// Member type properties and identities.
static_assert_1(std::is_integral<Channel::_integral>());
static_assert_1(std::is_enum<Channel::_enumerated>());

static_assert_1((std::is_same<short, Channel::_integral>()));
static_assert_1(!(std::is_same<int, Channel::_integral>()));

static_assert_1(sizeof(Channel) == sizeof(short));
static_assert_1(alignof(Channel) == alignof(short));

static_assert_1((std::is_same<decltype(Channel::Red), Channel::_enumerated>()));



// Traits.
static_assert_1(better_enums::is_better_enum<Channel>::value);
static_assert_1(better_enums::is_better_enum<test::Namespaced>::value);
static_assert_1(better_enums::is_better_enum<const Channel>::value);
static_assert_1(!better_enums::is_better_enum<int>::value);
static_assert_1(!better_enums::is_better_enum<Channel::_enumerated>::value);
static_assert_1(!better_enums::is_better_enum<Channel::_integral>::value);
static_assert_1((std::is_same<
    better_enums::is_better_enum<Channel>::value_type, bool>::value));
static_assert_1((std::is_same<
    better_enums::is_better_enum<Channel>::type,
    better_enums::is_better_enum<Channel> >::value));
static_assert_1(better_enums::is_better_enum<Channel>());
static_assert_1(better_enums::is_better_enum<Channel>()());



#if !defined(BETTER_ENUMS_STRICT_CONVERSION) && \
    ((defined(__clang__) && __clang_major__ >= 10) || \
     (!defined(__clang__) && defined(__GNUC__) && __GNUC__ >= 11) || \
     (!defined(__clang__) && defined(_MSC_VER) && _MSC_VER >= 1920))

namespace ranking_test {

struct Short {};
struct Int {};
struct Double {};

Short pick(short);
Int pick(int);
Double pick(double);

}

// Better Enums favor conversion to their underlying type.
static_assert_1((std::is_same<
    decltype(ranking_test::pick(Channel::_from_integral(0))),
    ranking_test::Short>::value));

#endif



// Supported constructors.

static_assert_1((std::is_constructible<Channel, Channel::_enumerated>()));
// "Passes" by causing a compilation error.
// static_assert_1(!(std::is_constructible<Channel, Channel::_integral>()));
// "Passes" on most compilers, passes on g++47 by causing a compilation error.
// static_assert_1(!(std::is_constructible<Channel, Depth>()));

// Commented out temporarily due to GCC 4.7- bug.
// static_assert_1(!std::is_default_constructible<Channel>());



// Intended implicit conversions.
static_assert_1((std::is_convertible<Channel::_enumerated, Channel>()));

// Regrettable implicit conversions.
static_assert_1((std::is_convertible<decltype(Channel::Red),
                                     Channel::_integral>()));

// Disallowed implicit conversions.
static_assert_1(!(std::is_convertible<Channel::_integral, Channel>()));
static_assert_1(!(std::is_convertible<Depth, Channel>()));
static_assert_1(!(std::is_convertible<Channel, Depth>()));

// Controllable implicit conversions.
static_assert_1(
    (std::is_convertible<Channel, Channel::_integral>() != STRICT));
static_assert_1(
    (std::is_convertible<Channel, Channel::_enumerated>() != STRICT));
static_assert_1(
    (std::is_convertible<decltype(+Channel::Red), Channel::_integral>()
        != STRICT));
static_assert_1(
    (std::is_convertible<decltype(Channel::_values()[0]), Channel::_integral>()
        != STRICT));



static_assert_1((+Depth::HighColor)._to_integral() == 40);
static_assert_1(Depth::_from_integral(40) == +Depth::HighColor);
static_assert_1(Depth::_from_integral_unchecked(40) == +Depth::HighColor);
static_assert_1(Depth::_from_integral_nothrow(40));
static_assert_1(*Depth::_from_integral_nothrow(40) == +Depth::HighColor);
static_assert_1(Depth::_is_valid(40));

static_assert_1(Channel::_from_string("Green") == +Channel::Green);
static_assert_1(Channel::_from_string_nocase("green") == +Channel::Green);
static_assert_1(*Channel::_from_string_nothrow("Green") == +Channel::Green);
static_assert_1(
    *Channel::_from_string_nocase_nothrow("green") == +Channel::Green);
static_assert_1(Channel::_is_valid("Green"));
static_assert_1(Channel::_is_valid_nocase("green"));

#ifdef BETTER_ENUMS_TEST_HAVE_STRING_VIEW
static_assert_1(Channel::_from_string(std::string_view("Green")) ==
                +Channel::Green);
static_assert_1(Channel::_is_valid(std::string_view("Green")));
#endif

static_assert_1(Channel::_size() == 3);
static_assert_1(Channel::_values().size() == 3);
static_assert_1(*Channel::_values().begin() == +Channel::Red);
static_assert_1(*(Channel::_values().end() - 1) == +Channel::Blue);
static_assert_1(Channel::_values()[1] == +Channel::Green);

static_assert_1((std::is_same<
    Channel::_value_iterable::value_type, Channel>()));
static_assert_1((std::is_same<
    Channel::_value_iterable::const_iterator,
    Channel::_value_iterator>()));
static_assert_1((std::is_same<
    Channel::_name_iterable::value_type, const char*>()));
static_assert_1((std::is_same<
    Channel::_name_iterable::const_iterator,
    Channel::_name_iterator>()));
static_assert_1(*Channel::_values().cbegin() == +Channel::Red);
static_assert_1(*(Channel::_values().cend() - 1) == +Channel::Blue);

namespace name_clash_test {

struct Foo {};
std::ostream& operator<<(std::ostream&, Foo);

BETTER_ENUM(Enum, int, ONE, TWO, THREE)

static_assert_1((std::is_same<decltype(std::declval<std::ostream&>() << +Enum::ONE), std::ostream&>()));

}

constexpr bool same_string(const char *r, const char *s, size_t index = 0)
{
    return
        r[index] == '\0' ? s[index] == '\0' :
        s[index] == '\0' ? false :
        r[index] != s[index] ? false :
        same_string(r, s, index + 1);
}

#ifdef BETTER_ENUMS_CONSTEXPR_TO_STRING

static_assert_1(same_string((+Depth::HighColor)._to_string(), "HighColor"));
static_assert_1(Depth::_names().size() == 2);
static_assert_1(same_string(*Depth::_names().begin(), "HighColor"));
static_assert_1(same_string(*(Depth::_names().end() - 1), "TrueColor"));
static_assert_1(same_string(Depth::_names()[0], "HighColor"));

#endif // #ifdef BETTER_ENUMS_CONSTEXPR_TO_STRING

#endif // #ifdef BETTER_ENUMS_HAVE_CONSTEXPR



#ifdef BETTER_ENUMS_HAVE_CONSTEXPR

namespace slow_enum_test {

SLOW_ENUM(SlowEnum, short, One = 1, Two, Three)

}

static_assert_1((+slow_enum_test::SlowEnum::One)._to_string()[3] == '\0');
static_assert_1(slow_enum_test::SlowEnum::_names()[0][0] == 'O');

namespace long_name_test {

SLOW_ENUM(
    LongName, short, AnInitializedEnumerandWithAVeryLongName = 7, ShortName = 2)

}

constexpr const char *const long_name_to_string =
    (+long_name_test::LongName::
         AnInitializedEnumerandWithAVeryLongName)._to_string();

static_assert_1(same_string(
    long_name_to_string,
    "AnInitializedEnumerandWithAVeryLongName"));
static_assert_1(same_string(
    long_name_test::LongName::_names()[0],
    "AnInitializedEnumerandWithAVeryLongName"));
static_assert_1(
    long_name_test::LongName::_from_string(
        "AnInitializedEnumerandWithAVeryLongName")
    == +long_name_test::LongName::
        AnInitializedEnumerandWithAVeryLongName);

#endif // #ifdef BETTER_ENUMS_HAVE_CONSTEXPR



#ifdef BETTER_ENUMS_HAVE_STD_OPTIONAL

#include <type_traits>

static_assert_1((std::is_convertible<
    better_enums::optional<Channel>&, std::optional<Channel>>()));
static_assert_1((std::is_convertible<
    const better_enums::optional<Channel>&, std::optional<Channel>>()));
static_assert_1((std::is_convertible<
    better_enums::optional<Channel>, std::optional<Channel>>()));
static_assert_1((std::is_constructible<
    std::optional<Channel>, better_enums::optional<Channel>>()));
static_assert_1((std::is_assignable<
    std::optional<Channel>&, better_enums::optional<Channel>>()));
static_assert_1(!(std::is_convertible<
    std::optional<Channel>, better_enums::optional<Channel>>()));
static_assert_1(!(std::is_convertible<
    better_enums::optional<Channel>, std::optional<Depth>>()));

#ifdef BETTER_ENUMS_HAVE_CONSTEXPR

constexpr better_enums::optional<Channel> constexpr_maybe_channel =
    Channel::_from_integral_nothrow(1);
constexpr std::optional<Channel> constexpr_std_channel =
    constexpr_maybe_channel;
static_assert_1(constexpr_maybe_channel.has_value());
static_assert_1(constexpr_std_channel.has_value());
static_assert_1(*constexpr_std_channel == +Channel::Green);

constexpr better_enums::optional<Channel> constexpr_empty_channel;
constexpr std::optional<Channel> constexpr_std_empty =
    constexpr_empty_channel;
static_assert_1(!constexpr_std_empty.has_value());

#endif // #ifdef BETTER_ENUMS_HAVE_CONSTEXPR

#endif // #ifdef BETTER_ENUMS_HAVE_STD_OPTIONAL



// Run-time testing.
class HashTests : public CxxTest::TestSuite {
  public:
    void test_same_values()
    {
#ifdef BETTER_ENUMS_HAVE_CONSTEXPR
        TS_ASSERT_EQUALS(
            std::hash<Channel>().operator()(Channel::Red),
            std::hash<std::size_t>().operator()(0));
        TS_ASSERT_EQUALS(
            std::hash<Channel>().operator()(Channel::Green),
            std::hash<std::size_t>().operator()(1));
        TS_ASSERT_EQUALS(
            std::hash<Channel>().operator()(Channel::Blue),
            std::hash<std::size_t>().operator()(2));
#endif // #ifdef BETTER_ENUMS_HAVE_CONSTEXPR
    }
};

class TraitsTests : public CxxTest::TestSuite {
  public:
    void test_is_better_enum()
    {
        TS_ASSERT(better_enums::is_better_enum<Channel>::value);
        TS_ASSERT(better_enums::is_better_enum<test::Namespaced>::value);
        TS_ASSERT(better_enums::is_better_enum<const Channel>::value);
        TS_ASSERT(!better_enums::is_better_enum<int>::value);
        TS_ASSERT(!better_enums::is_better_enum<Channel::_enumerated>::value);
        TS_ASSERT(!better_enums::is_better_enum<Channel::_integral>::value);

        better_enums::is_better_enum<Channel> channel_trait;
        better_enums::is_better_enum<int> int_trait;

        TS_ASSERT(channel_trait);
        TS_ASSERT(channel_trait());
        TS_ASSERT(!int_trait);
        TS_ASSERT(!int_trait());
        TS_ASSERT(better_enums::is_better_enum<Channel>::type::value);
    }
};

class SlowEnumTests : public CxxTest::TestSuite {
  public:
    void test_mixed_comparisons()
    {
#ifdef BETTER_ENUMS_HAVE_CONSTEXPR
        slow_enum_test::SlowEnum one = slow_enum_test::SlowEnum::One;

        TS_ASSERT(one == slow_enum_test::SlowEnum::One);
        TS_ASSERT(slow_enum_test::SlowEnum::One == one);
        TS_ASSERT(one < slow_enum_test::SlowEnum::Two);
#endif // #ifdef BETTER_ENUMS_HAVE_CONSTEXPR
    }

    void test_long_name_trimming()
    {
#ifdef BETTER_ENUMS_HAVE_CONSTEXPR
        const long_name_test::LongName value =
            +long_name_test::LongName:: AnInitializedEnumerandWithAVeryLongName;

        TS_ASSERT_EQUALS(
            strcmp(value._to_string(),
                   "AnInitializedEnumerandWithAVeryLongName"),
            0);
        TS_ASSERT_EQUALS(
            strcmp(long_name_test::LongName::_names()[0],
                   "AnInitializedEnumerandWithAVeryLongName"),
            0);
        TS_ASSERT_EQUALS(
            long_name_test::LongName::_from_string(
                "AnInitializedEnumerandWithAVeryLongName"),
            value);
        TS_ASSERT_EQUALS(
            long_name_test::LongName::_from_string("ShortName"),
            +long_name_test::LongName::ShortName);
#endif // #ifdef BETTER_ENUMS_HAVE_CONSTEXPR
    }
};

class TrailingCommaTests : public CxxTest::TestSuite {
  public:
    void test_enumeration()
    {
#ifdef BETTER_ENUMS_TEST_TRAILING_COMMA
        TS_ASSERT_EQUALS(TrailingComma::_size(), 2u);

        TS_ASSERT_EQUALS((+TrailingComma::First)._to_integral(), 0);
        TS_ASSERT_EQUALS((+TrailingComma::Second)._to_integral(), 7);

        TS_ASSERT_EQUALS(
            TrailingComma::_from_string("First"), +TrailingComma::First);
        TS_ASSERT_EQUALS(
            TrailingComma::_from_string("Second"), +TrailingComma::Second);

        TS_ASSERT_EQUALS(TrailingComma::_from_index(1), +TrailingComma::Second);
        TS_ASSERT_EQUALS((+TrailingComma::Second)._to_index(), 1u);
        TS_ASSERT_EQUALS(
            TrailingComma::_values()[1], +TrailingComma::Second);
        TS_ASSERT_EQUALS(strcmp(TrailingComma::_names()[1], "Second"), 0);
#endif
    }
};

class ComparisonTests : public CxxTest::TestSuite {
  public:
    void test_raw_enumerators()
    {
        TS_ASSERT(Channel::Red == Channel::Red);
        TS_ASSERT(Channel::Red != Channel::Green);
        TS_ASSERT(Channel::Red < Channel::Green);
    }

    void test_arithmetic()
    {
#ifndef BETTER_ENUMS_STRICT_CONVERSION
        Channel red = Channel::Red;
        TS_ASSERT(red == 0);
        TS_ASSERT(red < 1);
#endif
    }

    void test_mixed_comparisons()
    {
        Channel red = Channel::Red;
        Channel green = Channel::Green;
        Depth high = Depth::HighColor;
        test::Namespaced one = test::Namespaced::One;

        TS_ASSERT(red == Channel::Red);
        TS_ASSERT(Channel::Red == red);
        TS_ASSERT(red != Channel::Green);
        TS_ASSERT(Channel::Green != red);

        TS_ASSERT(red < Channel::Green);
        TS_ASSERT(Channel::Green < Channel::Blue);
        TS_ASSERT(red <= Channel::Red);
        TS_ASSERT(Channel::Red <= red);
        TS_ASSERT(Channel::Blue > Channel::Green);
        TS_ASSERT(green > red);
        TS_ASSERT(Channel::Blue >= Channel::Blue);
        TS_ASSERT(red >= Channel::Red);

        TS_ASSERT(high == Depth::HighColor);
        TS_ASSERT(Depth::HighColor == high);
        TS_ASSERT(Depth::TrueColor != high);

        TS_ASSERT(one == test::Namespaced::One);
        TS_ASSERT(test::Namespaced::Two != one);
    }
};

class EnumTests : public CxxTest::TestSuite {
  public:
    void test_constant_values()
    {
        TS_ASSERT_EQUALS((+Channel::Red)._to_integral(), 0);
        TS_ASSERT_EQUALS((+Channel::Green)._to_integral(), 1);
        TS_ASSERT_EQUALS((+Channel::Blue)._to_integral(), 2);
        TS_ASSERT_EQUALS((+Depth::HighColor)._to_integral(), 40);
        TS_ASSERT_EQUALS((+Depth::TrueColor)._to_integral(), 20);
    }

    void test_integral_conversions()
    {
        TS_ASSERT_EQUALS(Channel::_from_integral(1), +Channel::Green);
        TS_ASSERT_DIFFERS(Channel::_from_integral(1), +Channel::Blue);
        TS_ASSERT_EQUALS(Channel::_from_integral_unchecked(1), +Channel::Green);
        TS_ASSERT_DIFFERS(Channel::_from_integral_unchecked(1), +Channel::Blue);

        TS_ASSERT_THROWS(Channel::_from_integral(3),
                         const std::runtime_error&);
        TS_ASSERT_THROWS_NOTHING(Channel::_from_integral_unchecked(3));

        better_enums::optional<Channel> maybe_channel =
            Channel::_from_integral_nothrow(2);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Blue);
        TS_ASSERT(!Channel::_from_integral_nothrow(3));

        TS_ASSERT(Channel::_is_valid((Channel::_integral)0));
        TS_ASSERT(Channel::_is_valid(1));
        TS_ASSERT(Channel::_is_valid(2));
        TS_ASSERT(!Channel::_is_valid(3));
    }

    void test_string_conversions()
    {
        TS_ASSERT_EQUALS(strcmp((+Channel::Green)._to_string(), "Green"), 0);
        TS_ASSERT_EQUALS(strcmp((+Depth::HighColor)._to_string(),
                         "HighColor"), 0);

        TS_ASSERT_EQUALS(Channel::_from_string("Green"), +Channel::Green);
        TS_ASSERT_DIFFERS(Channel::_from_string("Green"), +Channel::Blue);
        TS_ASSERT_EQUALS(Channel::_from_string("Blue"), +Channel::Blue);
        TS_ASSERT_DIFFERS(Channel::_from_string("Blue"), +Channel::Green);
        TS_ASSERT_THROWS(Channel::_from_string("green"),
                         const std::runtime_error&);

        better_enums::optional<Channel> maybe_channel =
            Channel::_from_string_nothrow("Green");
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);
        TS_ASSERT(!Channel::_from_string_nothrow("green"));

        TS_ASSERT_EQUALS(Channel::_from_string_nocase("green"),
                         +Channel::Green);
        TS_ASSERT_DIFFERS(Channel::_from_string_nocase("green"),
                          +Channel::Blue);
        TS_ASSERT_EQUALS(Channel::_from_string_nocase("blue"),
                         +Channel::Blue);
        TS_ASSERT_DIFFERS(Channel::_from_string_nocase("blue"),
                          +Channel::Green);
        TS_ASSERT_THROWS(Channel::_from_string_nocase("a"),
                         const std::runtime_error&);

        maybe_channel = Channel::_from_string_nocase_nothrow("green");
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);
        TS_ASSERT(!Channel::_from_string_nocase_nothrow("greeen"));

        TS_ASSERT(Channel::_is_valid("Green"));
        TS_ASSERT(!Channel::_is_valid("green"));
        TS_ASSERT(Channel::_is_valid_nocase("green"));
        TS_ASSERT(!Channel::_is_valid_nocase("greeen"));
    }

    void test_string_like_conversions()
    {
        std::string green("Green");
        std::string green_lower("green");
        std::string blue("Blue");
        std::string invalid("greeen");
        std::string embedded_null("Green\0x", 7);
        char name[] = "Green";

        TS_ASSERT_EQUALS(Channel::_from_string(green), +Channel::Green);
        TS_ASSERT_EQUALS(
            Channel::_from_string(std::string("Blue")), +Channel::Blue);
        TS_ASSERT_THROWS(
            Channel::_from_string(green_lower), const std::runtime_error&);
        TS_ASSERT_THROWS(
            Channel::_from_string(embedded_null), const std::runtime_error&);

        better_enums::optional<Channel> maybe_channel =
            Channel::_from_string_nothrow(green);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);
        TS_ASSERT(!Channel::_from_string_nothrow(invalid));
        TS_ASSERT(!Channel::_from_string_nothrow(embedded_null));

        TS_ASSERT_EQUALS(
            Channel::_from_string_nocase(green_lower), +Channel::Green);
        TS_ASSERT_THROWS(
            Channel::_from_string_nocase(invalid), const std::runtime_error&);
        maybe_channel = Channel::_from_string_nocase_nothrow(green_lower);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);
        TS_ASSERT(!Channel::_from_string_nocase_nothrow(invalid));

        TS_ASSERT(Channel::_is_valid(green));
        TS_ASSERT(!Channel::_is_valid(green_lower));
        TS_ASSERT(!Channel::_is_valid(invalid));
        TS_ASSERT(!Channel::_is_valid(embedded_null));
        TS_ASSERT(Channel::_is_valid_nocase(green_lower));
        TS_ASSERT(!Channel::_is_valid_nocase(invalid));

        TS_ASSERT_EQUALS(Channel::_from_string(name), +Channel::Green);
        TS_ASSERT_EQUALS(Channel::_from_string(blue), +Channel::Blue);
    }

    void test_string_view_conversions()
    {
#ifdef BETTER_ENUMS_TEST_HAVE_STRING_VIEW
        std::string_view green("Green");
        std::string_view green_lower("green");
        std::string_view invalid("greeen");
        std::string_view embedded_null("Blue\0x", 6);

        TS_ASSERT_EQUALS(Channel::_from_string(green), +Channel::Green);
        TS_ASSERT_THROWS(
            Channel::_from_string(green_lower), const std::runtime_error&);
        TS_ASSERT_THROWS(
            Channel::_from_string(embedded_null), const std::runtime_error&);

        better_enums::optional<Channel> maybe_channel =
            Channel::_from_string_nothrow(green);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);
        TS_ASSERT(!Channel::_from_string_nothrow(invalid));
        TS_ASSERT(!Channel::_from_string_nothrow(embedded_null));

        TS_ASSERT_EQUALS(
            Channel::_from_string_nocase(green_lower), +Channel::Green);
        TS_ASSERT_THROWS(
            Channel::_from_string_nocase(invalid), const std::runtime_error&);
        maybe_channel = Channel::_from_string_nocase_nothrow(green_lower);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);
        TS_ASSERT(!Channel::_from_string_nocase_nothrow(invalid));

        TS_ASSERT(Channel::_is_valid(green));
        TS_ASSERT(!Channel::_is_valid(green_lower));
        TS_ASSERT(!Channel::_is_valid(invalid));
        TS_ASSERT(!Channel::_is_valid(embedded_null));
        TS_ASSERT(Channel::_is_valid_nocase(green_lower));
        TS_ASSERT(!Channel::_is_valid_nocase(invalid));
#endif
    }

    // The primary thing being tested here is that this compiles at all, that
    // is, the right overloads were chosen. See the definitions of the test
    // types above.
    void test_string_like_conversion_compatibility()
    {
        test::ConstConvertibleString const_green("Green");
        test::ConstConvertibleString const_green_lower("green");
        test::NonConstConvertibleString nonconst_green("Green");
        test::NonConstConvertibleString nonconst_green_lower("green");

        TS_ASSERT_EQUALS(Channel::_from_string(const_green), +Channel::Green);
        TS_ASSERT_THROWS(
            Channel::_from_string(const_green_lower),
            const std::runtime_error&);
        TS_ASSERT_EQUALS(
            Channel::_from_string(nonconst_green), +Channel::Green);
        TS_ASSERT_THROWS(
            Channel::_from_string(nonconst_green_lower),
            const std::runtime_error&);

        better_enums::optional<Channel> maybe_channel =
            Channel::_from_string_nothrow(const_green);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);
        TS_ASSERT(!Channel::_from_string_nothrow(const_green_lower));
        maybe_channel = Channel::_from_string_nothrow(nonconst_green);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);

        TS_ASSERT_EQUALS(
            Channel::_from_string_nocase(const_green_lower), +Channel::Green);
        TS_ASSERT_EQUALS(
            Channel::_from_string_nocase(nonconst_green_lower),
            +Channel::Green);

        maybe_channel =
            Channel::_from_string_nocase_nothrow(const_green_lower);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);
        maybe_channel =
            Channel::_from_string_nocase_nothrow(nonconst_green_lower);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);

        TS_ASSERT(Channel::_is_valid(const_green));
        TS_ASSERT(!Channel::_is_valid(const_green_lower));
        TS_ASSERT(Channel::_is_valid(nonconst_green));
        TS_ASSERT(Channel::_is_valid_nocase(const_green_lower));
        TS_ASSERT(Channel::_is_valid_nocase(nonconst_green_lower));

        test::ChannelIntegralId zero(0);
        test::ChannelIntegralId three(3);
        test::NonConstChannelIntegralId one(1);
        TS_ASSERT(Channel::_is_valid(zero));
        TS_ASSERT(!Channel::_is_valid(three));
        TS_ASSERT(Channel::_is_valid(one));
    }

    void test_value_iterable()
    {
        TS_ASSERT_EQUALS(Channel::_size(), 3);
        TS_ASSERT_EQUALS(Depth::_size(), 2);
        TS_ASSERT_EQUALS(Channel::_values().size(), Channel::_size());
        TS_ASSERT_EQUALS(*Channel::_values().begin(), +Channel::Red);
        TS_ASSERT_EQUALS(*(Channel::_values().begin() + 1), +Channel::Green);
        TS_ASSERT_EQUALS(*(Channel::_values().begin() + 2), +Channel::Blue);
        TS_ASSERT_EQUALS(Channel::_values()[1], +Channel::Green);
        TS_ASSERT_EQUALS(Channel::_values()[2], +Channel::Blue);

        Channel::_value_iterator    value_iterator = Channel::_values().begin();
        TS_ASSERT_EQUALS(*value_iterator, +Channel::Red);
        TS_ASSERT_DIFFERS(value_iterator, Channel::_values().end());

        ++value_iterator;
        TS_ASSERT_EQUALS(*value_iterator, +Channel::Green);
        TS_ASSERT_DIFFERS(value_iterator, Channel::_values().end());

        ++value_iterator;
        TS_ASSERT_EQUALS(*value_iterator, +Channel::Blue);
        TS_ASSERT_DIFFERS(value_iterator, Channel::_values().end());

        ++value_iterator;
        TS_ASSERT_EQUALS(value_iterator, Channel::_values().end());

        const Channel::_value_iterable  values = Channel::_values();
        const Channel::_value_iterable::const_iterator const_iterator =
            values.cbegin();
        TS_ASSERT_EQUALS(values.cbegin(), values.begin());
        TS_ASSERT_EQUALS(values.cend(), values.end());
        TS_ASSERT_EQUALS(*const_iterator, +Channel::Red);
        TS_ASSERT_EQUALS(*(values.cend() - 1), +Channel::Blue);
    }

    void test_name_iterable()
    {
        TS_ASSERT_EQUALS(Channel::_names().size(), Channel::_size());
        TS_ASSERT_EQUALS(strcmp(*Channel::_names().begin(), "Red"), 0);
        TS_ASSERT_EQUALS(strcmp(Channel::_names()[0], "Red"), 0);
        TS_ASSERT_EQUALS(strcmp(Depth::_names()[0], "HighColor"), 0);

        const Channel::_name_iterable   names = Channel::_names();
        const Channel::_name_iterable::const_iterator const_iterator =
            names.cbegin();
        TS_ASSERT_EQUALS(names.cbegin(), names.begin());
        TS_ASSERT_EQUALS(names.cend(), names.end());
        TS_ASSERT_EQUALS(strcmp(*const_iterator, "Red"), 0);
        TS_ASSERT_EQUALS(strcmp(*(names.cend() - 1), "Blue"), 0);

        Channel::_name_iterator     name_iterator = Channel::_names().begin();
        TS_ASSERT_EQUALS(strcmp(*name_iterator, "Red"), 0);
        TS_ASSERT_DIFFERS(name_iterator, Channel::_names().end());

        ++name_iterator;
        TS_ASSERT_EQUALS(strcmp(*name_iterator, "Green"), 0);
        TS_ASSERT_DIFFERS(name_iterator, Channel::_names().end());

        ++name_iterator;
        TS_ASSERT_EQUALS(strcmp(*name_iterator, "Blue"), 0);
        TS_ASSERT_DIFFERS(name_iterator, Channel::_names().end());

        ++name_iterator;
        TS_ASSERT_EQUALS(name_iterator, Channel::_names().end());
    }

    void test_type_name()
    {
        TS_ASSERT_EQUALS(strcmp(Channel::_name(), "Channel"), 0);
        TS_ASSERT_EQUALS(strcmp(Depth::_name(), "Depth"), 0);
        TS_ASSERT_EQUALS(strcmp(Compression::_name(), "Compression"), 0);
    }

    void test_alias()
    {
        TS_ASSERT_EQUALS(Compression::Default, Compression::Huffman);
    }

    void test_namespaced()
    {
        TS_ASSERT_EQUALS((+test::Namespaced::One)._to_integral(), 0);
        TS_ASSERT_EQUALS(test::Namespaced::_from_integral(0),
                         +test::Namespaced::One);
        TS_ASSERT_EQUALS(strcmp((+test::Namespaced::One)._to_string(), "One"),
                         0);
        TS_ASSERT_EQUALS(test::Namespaced::_from_string("Two"),
                         +test::Namespaced::Two);

        TS_ASSERT_EQUALS(test::Namespaced::_values()[0],
                         +test::Namespaced::One);
        TS_ASSERT_EQUALS(strcmp(test::Namespaced::_names()[0], "One"), 0);

        TS_ASSERT_EQUALS(*test::Namespaced::_values().begin(),
                         +test::Namespaced::One);
        TS_ASSERT_EQUALS(strcmp(*test::Namespaced::_names().begin(), "One"), 0);
    }

    void test_to_index()
    {
        TS_ASSERT_EQUALS((+Channel::Red)._to_index(), 0);
        TS_ASSERT_EQUALS((+Channel::Green)._to_index(), 1);
        TS_ASSERT_EQUALS((+Channel::Blue)._to_index(), 2);

        TS_ASSERT_EQUALS((+Depth::HighColor)._to_index(), 0);
        TS_ASSERT_EQUALS((+Depth::TrueColor)._to_index(), 1);

        TS_ASSERT_EQUALS((+Compression::None)._to_index(), 0);
        TS_ASSERT_EQUALS((+Compression::Huffman)._to_index(), 1);
        // Default has the same value as Huffman, so this returns the index of
        // Huffman in the enum.
        TS_ASSERT_EQUALS((+Compression::Default)._to_index(), 1);
    }

	void test_from_index()
	{
        TS_ASSERT_EQUALS((+Channel::Red), Channel::_from_index(0));
        TS_ASSERT_EQUALS((+Channel::Green), Channel::_from_index(1));
        TS_ASSERT_EQUALS((+Channel::Blue), Channel::_from_index(2));
        TS_ASSERT_THROWS(Channel::_from_index(42),
                         const std::runtime_error&);

        TS_ASSERT_EQUALS((+Depth::HighColor), Depth::_from_index(0));
        TS_ASSERT_EQUALS((+Depth::TrueColor), Depth::_from_index(1));
        TS_ASSERT_THROWS(Depth::_from_index(42),
                         const std::runtime_error&);

        TS_ASSERT_EQUALS((+Compression::None), Compression::_from_index(0));
        TS_ASSERT_EQUALS((+Compression::Huffman), Compression::_from_index(1));
        TS_ASSERT_EQUALS((+Compression::Default), Compression::_from_index(2));
        TS_ASSERT_THROWS(Compression::_from_index(42),
                         const std::runtime_error&);
	}

    void test_from_index_nothrow()
    {
		better_enums::optional<Channel> maybe_channel = Channel::_from_index_nothrow(0);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Red);

		maybe_channel = Channel::_from_index_nothrow(1);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);

		maybe_channel = Channel::_from_index_nothrow(2);
        TS_ASSERT(maybe_channel);
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Blue);

		maybe_channel = Channel::_from_index_nothrow(45);
		TS_ASSERT(!maybe_channel);

		better_enums::optional<Depth> maybe_depth = Depth::_from_index_nothrow(0);
        TS_ASSERT(maybe_depth);
        TS_ASSERT_EQUALS(*maybe_depth, +Depth::HighColor);

		maybe_depth = Depth::_from_index_nothrow(1);
        TS_ASSERT(maybe_depth);
        TS_ASSERT_EQUALS(*maybe_depth, +Depth::TrueColor);

		maybe_depth = Depth::_from_index_nothrow(45);
		TS_ASSERT(!maybe_depth);

		better_enums::optional<Compression> maybe_compression = Compression::_from_index_nothrow(0);
        TS_ASSERT(maybe_compression);
        TS_ASSERT_EQUALS(*maybe_compression, +Compression::None);

		maybe_compression = Compression::_from_index_nothrow(1);
        TS_ASSERT(maybe_compression);
        TS_ASSERT_EQUALS(*maybe_compression, +Compression::Huffman);

		maybe_compression = Compression::_from_index_nothrow(2);
        TS_ASSERT(maybe_compression);
        TS_ASSERT_EQUALS(*maybe_compression, +Compression::Default);

		maybe_compression = Compression::_from_index_nothrow(45);
		TS_ASSERT(!maybe_compression);
    }

	void test_from_index_unchecked()
	{

        TS_ASSERT_EQUALS((+Channel::Red), Channel::_from_index_unchecked(0));
        TS_ASSERT_EQUALS((+Channel::Green), Channel::_from_index_unchecked(1));
        TS_ASSERT_EQUALS((+Channel::Blue), Channel::_from_index_unchecked(2));

        TS_ASSERT_EQUALS((+Depth::HighColor), Depth::_from_index_unchecked(0));
        TS_ASSERT_EQUALS((+Depth::TrueColor), Depth::_from_index_unchecked(1));

        TS_ASSERT_EQUALS((+Compression::None), Compression::_from_index_unchecked(0));
        TS_ASSERT_EQUALS((+Compression::Huffman), Compression::_from_index_unchecked(1));
        TS_ASSERT_EQUALS((+Compression::Default), Compression::_from_index_unchecked(2));
	}

    void test_optional_has_value()
    {
        better_enums::optional<Channel> empty;
        TS_ASSERT(!empty.has_value());

        better_enums::optional<Channel> maybe_channel =
            Channel::_from_string_nothrow("Green");
        TS_ASSERT(maybe_channel.has_value());
        TS_ASSERT_EQUALS(*maybe_channel, +Channel::Green);

        better_enums::optional<Channel> failed =
            Channel::_from_integral_nothrow(3);
        TS_ASSERT(!failed.has_value());
    }

    void test_std_optional_implicit_conversion()
    {
#ifdef BETTER_ENUMS_HAVE_STD_OPTIONAL
        better_enums::optional<Channel> empty;
        std::optional<Channel> std_empty = empty;
        TS_ASSERT(!std_empty.has_value());

        std::optional<Channel> std_green =
            Channel::_from_string_nothrow("Green");
        TS_ASSERT(std_green.has_value());
        TS_ASSERT_EQUALS(*std_green, +Channel::Green);

        std::optional<Channel> std_red =
            Channel::_from_integral_nothrow(0);
        TS_ASSERT(std_red.has_value());
        TS_ASSERT_EQUALS(*std_red, +Channel::Red);

        std::optional<Channel> std_blue =
            Channel::_from_index_nothrow(2);
        TS_ASSERT(std_blue.has_value());
        TS_ASSERT_EQUALS(*std_blue, +Channel::Blue);

        std::optional<Channel> std_failed_string =
            Channel::_from_string_nothrow("green");
        TS_ASSERT(!std_failed_string.has_value());

        std::optional<Channel> std_failed_integral =
            Channel::_from_integral_nothrow(3);
        TS_ASSERT(!std_failed_integral.has_value());

        std::optional<Channel> std_failed_index =
            Channel::_from_index_nothrow(42);
        TS_ASSERT(!std_failed_index.has_value());

        better_enums::optional<Channel> maybe_blue =
            Channel::_from_string_nothrow("Blue");
        const better_enums::optional<Channel> const_maybe_blue = maybe_blue;
        std::optional<Channel> from_lvalue = maybe_blue;
        std::optional<Channel> from_const_lvalue = const_maybe_blue;
        TS_ASSERT(from_lvalue.has_value());
        TS_ASSERT(from_const_lvalue.has_value());
        TS_ASSERT_EQUALS(*from_lvalue, +Channel::Blue);
        TS_ASSERT_EQUALS(*from_const_lvalue, +Channel::Blue);

        std::optional<Channel> assigned;
        assigned = maybe_blue;
        TS_ASSERT(assigned.has_value());
        TS_ASSERT_EQUALS(*assigned, +Channel::Blue);
        assigned = better_enums::optional<Channel>();
        TS_ASSERT(!assigned.has_value());
#endif
    }

    // https://github.com/aantron/better-enums/issues/34
    void test_bool_underlying()
    {
        Boolean true_value = Boolean::TrueValue;
        Boolean false_value = Boolean::FalseValue;

        TS_ASSERT(true_value._to_integral());
        TS_ASSERT(!false_value._to_integral());
        TS_ASSERT(Boolean::_from_integral(true)._to_integral());
        TS_ASSERT(!Boolean::_from_integral(false)._to_integral());
    }
};

class SwitchTests : public CxxTest::TestSuite {
  public:
    void test_strict_switch()
    {
#if defined(BETTER_ENUMS_STRICT_CONVERSION) && \
    defined(BETTER_ENUMS_HAVE_CONSTEXPR)
        Channel channel = Channel::Green;
        int result = 0;

        switch (channel) {
            case +Channel::Red:   result = 1; break;
            case +Channel::Green: result = 2; break;
            case +Channel::Blue:  result = 3; break;
        }

        TS_ASSERT_EQUALS(result, 2);
#endif
    }
};



BETTER_ENUM(InternalNameCollisions, int,
            EnumClassForSwitchStatements, PutNamesInThisScopeAlso,
            force_initialization, value_array, raw_names, name_storage,
            name_array, initialized, the_raw_names, the_name_array)
