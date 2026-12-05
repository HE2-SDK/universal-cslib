#pragma once
#include <ucsl/math.h>
#include <simple-reflection/simple-reflection.h>
#include <ucsl-reflection/operators.h>
#include <ucsl-reflection/reflections/basic-types.h>

// reversed from files

namespace ucsl::resources::okern::v1::reflections {
    using namespace simplerfl;
    using namespace ucsl::reflection;

    namespace impl = ::ucsl::resources::okern::v1::reflections;

    struct SubCharacter : simplerfl::nominal<structure<impl::SubCharacter, "SubCharacter", void,
        field<wchar_t, "character">,
        field<short, "spacing">
    >> {};

    struct Character : simplerfl::nominal<structure<impl::Character, "Character", void,
        field<wchar_t, "character">,
        field<unsigned short, "subCharCount">,
        field<dynamic_carray<SubCharacter, field_resolver<"subCharCount">>*, "subChars">
    >> {};

    struct OkernData : simplerfl::nominal<structure<impl::OkernData, "OkernData", void,
        field<unsigned int, "version">,
        field<unsigned int, "charCount">,
        field<dynamic_carray<Character, field_resolver<"charCount">>*, "chars">
        field<const char*, "fontName">
    >> {};
}

namespace simplerfl {
    template<> struct canonical<ucsl::resources::okern::v1::SubCharacter> { using type = ucsl::resources::okern::v1::reflections::SubCharacter; };
    template<> struct canonical<ucsl::resources::okern::v1::Character> { using type = ucsl::resources::okern::v1::reflections::Character; };
    template<> struct canonical<ucsl::resources::okern::v1::OkernData> { using type = ucsl::resources::okern::v1::reflections::OkernData; };
}
