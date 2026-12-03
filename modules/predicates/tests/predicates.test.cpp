#include <gmock/gmock.h>

#include <zx/predicates.hpp>

TEST(predicates, eq)
{
    const auto pred = zx::predicates::eq(42);

    EXPECT_THAT(pred.test(42), true);
    EXPECT_THAT(pred.test(43), false);
    EXPECT_THAT(pred(42), true);
    EXPECT_THAT(pred(43), false);
}

TEST(predicates, all)
{
    const auto pred
        = zx::predicates::all(zx::predicates::ge(1000), zx::predicates::lt(1100), zx::predicates::divisible_by(7));

    EXPECT_THAT(pred(0), false);
    EXPECT_THAT(pred(100), false);
    EXPECT_THAT(pred(1000), false);
    EXPECT_THAT(pred(1001), true);
    EXPECT_THAT(pred(1099), true);
    EXPECT_THAT(pred(1100), false);
}

TEST(predicates, any)
{
    const auto pred = zx::predicates::any(100, zx::predicates::all(zx::predicates::gt(1000), zx::predicates::lt(1100)));

    EXPECT_THAT(pred(0), false);
    EXPECT_THAT(pred(100), true);
    EXPECT_THAT(pred(1000), false);
    EXPECT_THAT(pred(1001), true);
    EXPECT_THAT(pred(1099), true);
    EXPECT_THAT(pred(1100), false);
}

TEST(predicates, is_not)
{
    const auto pred = zx::predicates::is_not(42);

    EXPECT_THAT(pred.test(42), false);
    EXPECT_THAT(pred.test(43), true);
    EXPECT_THAT(pred(42), false);
    EXPECT_THAT(pred(43), true);
}

TEST(predicates, items_any)
{
    const auto pred = zx::predicates::items_any(3);

    EXPECT_THAT(pred(std::vector<int>{}), false);
    EXPECT_THAT(pred(std::vector{ -1, -2, -3 }), false);
    EXPECT_THAT(pred(std::vector{ -1, 0, -3 }), false);
    EXPECT_THAT(pred(std::vector{ -1, 0, 3 }), true);
}

TEST(predicates, items_none)
{
    const auto pred = zx::predicates::items_none(zx::predicates::gt(0));

    EXPECT_THAT(pred(std::vector<int>{}), true);
    EXPECT_THAT(pred(std::vector{ -1, -2, -3 }), true);
    EXPECT_THAT(pred(std::vector{ -1, 0, -3 }), true);
    EXPECT_THAT(pred(std::vector{ -1, 0, 3 }), false);
}

TEST(predicates, items_all)
{
    const auto pred = zx::predicates::items_all(zx::predicates::gt(0));

    EXPECT_THAT(pred(std::vector<int>{}), true);
    EXPECT_THAT(pred(std::vector{ 1, 2, 3 }), true);
    EXPECT_THAT(pred(std::vector{ -1, 0, 1 }), false);
}

TEST(predicates, items_count)
{
    const auto pred = zx::predicates::items_count(zx::predicates::all(zx::predicates::ge(3), zx::predicates::lt(5)));

    EXPECT_THAT(pred(std::vector<int>{}), false);
    EXPECT_THAT(pred(std::vector{ 1, 2 }), false);
    EXPECT_THAT(pred(std::vector{ 1, 2, 3 }), true);
    EXPECT_THAT(pred(std::vector{ 1, 2, 3, 4 }), true);
    EXPECT_THAT(pred(std::vector{ 1, 2, 3, 4, 5 }), false);
}

TEST(predicates, items_are)
{
    const auto pred = zx::predicates::items_are(5, zx::predicates::ge(10), zx::predicates::divisible_by(3));

    EXPECT_THAT(pred(std::vector{ 5, 11, 21 }), true);
    EXPECT_THAT(pred(std::vector{ 5, 100, 6 }), true);
    EXPECT_THAT(pred(std::vector{ 5, 11, 22 }), false);
    EXPECT_THAT(pred(std::vector{ 5, 11, 21, 0 }), false);
    EXPECT_THAT(pred(std::vector{ 5, 11 }), false);
}

namespace
{

struct TestStruct
{
    int a;
    std::string b;

    int get_a() const { return a; }
    const std::string& get_b() const { return b; }
};

}  // namespace

TEST(predicates, field)
{
    using namespace std::string_literals;

    const auto pred = zx::predicates::all(
        zx::predicates::field(&TestStruct::a)(zx::predicates::ge(10)),
        zx::predicates::field(&TestStruct::b)(zx::predicates::ne("x"s)));

    EXPECT_THAT(pred(TestStruct{ 5, "x" }), false);
    EXPECT_THAT(pred(TestStruct{ 5, "hello" }), false);
    EXPECT_THAT(pred(TestStruct{ 10, "x" }), false);
    EXPECT_THAT(pred(TestStruct{ 10, "hello" }), true);
}

TEST(predicates, property)
{
    using namespace std::string_literals;

    const auto pred = zx::predicates::all(
        zx::predicates::property(&TestStruct::get_a)(zx::predicates::ge(10)),
        zx::predicates::property(&TestStruct::get_b)(zx::predicates::ne("x"s)));

    EXPECT_THAT(pred(TestStruct{ 5, "x" }), false);
    EXPECT_THAT(pred(TestStruct{ 5, "hello" }), false);
    EXPECT_THAT(pred(TestStruct{ 10, "x" }), false);
    EXPECT_THAT(pred(TestStruct{ 10, "hello" }), true);
}

TEST(predicates, result_of)
{
    using namespace std::string_literals;

    const auto pred = zx::predicates::result_of(
        [](const TestStruct& s) { return static_cast<std::size_t>(s.a) + s.b.size(); })(zx::predicates::ge(10U));

    EXPECT_THAT(pred(TestStruct{ 5, "x" }), false);
    EXPECT_THAT(pred(TestStruct{ 10, "x" }), true);
}