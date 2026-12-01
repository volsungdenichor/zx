#include <gmock/gmock.h>

#include <zx/maybe.hpp>

TEST(maybe_t, default_constructed_is_empty)
{
    zx::maybe_t<int> m;
    EXPECT_FALSE(m.has_value());
}

TEST(maybe_t, constructed_with_value_is_not_empty)
{
    zx::maybe_t<int> m{ 42 };
    EXPECT_TRUE(m.has_value());
}

TEST(maybe_t, constructed_with_none_is_empty)
{
    zx::maybe_t<int> m{ zx::none };
    EXPECT_FALSE(m.has_value());
}

TEST(maybe_t, value)
{
    zx::maybe_t<int> m{ 42 };
    EXPECT_THAT(*m, 42);
    EXPECT_THAT(m.value(), 42);
}

TEST(maybe_t, value_of_the_maybe_ref)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };
    EXPECT_THAT(*m, 42);
    EXPECT_THAT(m.value(), 42);
    EXPECT_THAT(*m, testing::Ref(value));
}

TEST(maybe_t, copy_constructed_maybe_copies_value)
{
    zx::maybe_t<int> m1{ 42 };
    zx::maybe_t<int> m2{ m1 };
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);
    EXPECT_THAT(m1 == m2, testing::IsTrue());
}

TEST(maybe_t, move_constructed_maybe_moves_value)
{
    zx::maybe_t<std::string> m1{ "hello" };
    zx::maybe_t<std::string> m2{ std::move(m1) };
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, "hello");
}

TEST(maybe_t, maybe_equality)
{
    zx::maybe_t<int> m1{ 42 };
    zx::maybe_t<int> m2{ 42 };
    zx::maybe_t<int> m3{ 43 };
    zx::maybe_t<int> m4 = zx::none;

    EXPECT_THAT(m1 == m2, testing::IsTrue());
    EXPECT_THAT(m1 != m2, testing::IsFalse());
    EXPECT_THAT(m1 == m3, testing::IsFalse());
    EXPECT_THAT(m1 != m3, testing::IsTrue());
    EXPECT_THAT(m1 == m4, testing::IsFalse());
    EXPECT_THAT(m1 != m4, testing::IsTrue());
    EXPECT_THAT(m4 == zx::none, testing::IsTrue());
    EXPECT_THAT(m4 != zx::none, testing::IsFalse());
}

TEST(maybe_t, maybe_ref_equality)
{
    int value1 = 42;
    int value2 = 42;
    int value3 = 43;

    zx::maybe_t<int&> m1{ value1 };
    zx::maybe_t<int&> m2{ value1 };
    zx::maybe_t<int&> m3{ value2 };
    zx::maybe_t<int&> m4{ value3 };
    zx::maybe_t<int&> m5 = zx::none;

    EXPECT_THAT(m1 == m2, testing::IsTrue());
    EXPECT_THAT(m1 != m2, testing::IsFalse());
    EXPECT_THAT(m1 == m3, testing::IsTrue());
    EXPECT_THAT(m1 != m3, testing::IsFalse());
    EXPECT_THAT(m1 == m4, testing::IsFalse());
    EXPECT_THAT(m1 != m4, testing::IsTrue());
    EXPECT_THAT(m1 == m5, testing::IsFalse());
    EXPECT_THAT(m1 != m5, testing::IsTrue());
    EXPECT_THAT(m5 == zx::none, testing::IsTrue());
    EXPECT_THAT(m5 != zx::none, testing::IsFalse());
}

TEST(maybe_t, maybe_and_then)
{
    zx::maybe_t<int> m{ 42 };
    auto m2 = m |= zx::maybe::and_then([](int value) { return zx::maybe_t<std::string>{ std::to_string(value) }; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, "42");

    zx::maybe_t<int> empty = zx::none;
    auto m3 = empty |= zx::maybe::and_then([](int value) { return zx::maybe_t<std::string>{ std::to_string(value) }; });
    EXPECT_THAT(m3.has_value(), testing::IsFalse());
}

TEST(maybe_t, maybe_ref_and_then)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };
    auto m2 = m |= zx::maybe::and_then([](int& v) { return zx::maybe_t<std::string>{ std::to_string(v) }; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, "42");

    zx::maybe_t<int&> empty = zx::none;
    auto m3 = empty |= zx::maybe::and_then([](int& v) { return zx::maybe_t<std::string>{ std::to_string(v) }; });
    EXPECT_THAT(m3.has_value(), testing::IsFalse());
}

TEST(maybe_t, maybe_transform)
{
    zx::maybe_t<int> m{ 42 };
    auto m2 = m |= zx::maybe::transform([](int value) { return std::to_string(value); });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, "42");

    zx::maybe_t<int> empty = zx::none;
    auto m3 = empty |= zx::maybe::transform([](int value) { return std::to_string(value); });
    EXPECT_THAT(m3.has_value(), testing::IsFalse());
}

TEST(maybe_t, maybe_ref_transform)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };
    auto m2 = m |= zx::maybe::transform([](int& v) { return std::to_string(v); });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, "42");

    zx::maybe_t<int&> empty = zx::none;
    auto m3 = empty |= zx::maybe::transform([](int& v) { return std::to_string(v); });
    EXPECT_THAT(m3.has_value(), testing::IsFalse());
}

TEST(maybe_t, maybe_value_or)
{
    zx::maybe_t<int> m{ 42 };
    EXPECT_THAT(m |= zx::maybe::value_or(0), 42);

    zx::maybe_t<int> empty = zx::none;
    EXPECT_THAT(empty |= zx::maybe::value_or(0), 0);
}

TEST(maybe_t, maybe_ref_value_or)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };
    EXPECT_THAT(m |= zx::maybe::value_or(0), 42);

    zx::maybe_t<int&> empty = zx::none;
    EXPECT_THAT(empty |= zx::maybe::value_or(0), 0);
}

TEST(maybe_t, maybe_ref_modification)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };
    *m = 100;
    EXPECT_THAT(value, 100);
}

TEST(maybe_t, maybe_no_value_access_throws)
{
    zx::maybe_t<int> m = zx::none;
    EXPECT_THAT([&] { *m; }, testing::ThrowsMessage<zx::bad_maybe_access>(testing::HasSubstr("bad_maybe_access")));
    EXPECT_THAT([&] { m.value(); }, testing::ThrowsMessage<zx::bad_maybe_access>(testing::HasSubstr("bad_maybe_access")));
}

TEST(maybe_t, maybe_ref_no_value_access_throws)
{
    zx::maybe_t<int&> m = zx::none;
    EXPECT_THAT([&] { *m; }, testing::ThrowsMessage<zx::bad_maybe_access>(testing::HasSubstr("bad_maybe_access")));
    EXPECT_THAT([&] { m.value(); }, testing::ThrowsMessage<zx::bad_maybe_access>(testing::HasSubstr("bad_maybe_access")));
}

TEST(maybe_t, maybe_ref_assignment_rebinds_the_reference)
{
    int value1 = 42;
    int value2 = 100;
    zx::maybe_t<int&> m1{ value1 };
    zx::maybe_t<int&> m2{ value2 };

    m1 = m2;
    EXPECT_THAT(m1.has_value(), testing::IsTrue());
    EXPECT_THAT(*m1, 100);
    EXPECT_THAT(value1, 42);
}

TEST(maybe_t, maybe_ref_assignment_to_none)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };

    m = zx::none;
    EXPECT_THAT(m.has_value(), testing::IsFalse());
    EXPECT_THAT(value, 42);
}

TEST(maybe_t, maybe_ref_assignment_from_none)
{
    zx::maybe_t<int&> m1 = zx::none;
    int value = 42;
    zx::maybe_t<int&> m2{ value };

    m1 = m2;
    EXPECT_THAT(m1.has_value(), testing::IsTrue());
    EXPECT_THAT(*m1, 42);
}

TEST(maybe_t, maybe_ref_filter)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };

    auto m2 = m |= zx::maybe::filter([](int v) { return v == 42; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);

    auto m3 = m |= zx::maybe::filter([](int v) { return v != 42; });
    EXPECT_THAT(m3.has_value(), testing::IsFalse());
}

TEST(maybe_t, maybe_filter)
{
    zx::maybe_t<int> m{ 42 };

    auto m2 = m |= zx::maybe::filter([](int v) { return v == 42; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);

    auto m3 = m |= zx::maybe::filter([](int v) { return v != 42; });
    EXPECT_THAT(m3.has_value(), testing::IsFalse());
}

TEST(maybe_t, maybe_ref_or_else)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };

    auto m2 = m |= zx::maybe::or_else([]() { return zx::maybe_t<int&>{}; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);

    zx::maybe_t<int&> empty = zx::none;
    auto m3 = empty |= zx::maybe::or_else([&]() { return zx::maybe_t<int&>{ value }; });
    EXPECT_THAT(m3.has_value(), testing::IsTrue());
    EXPECT_THAT(*m3, 42);
}

TEST(maybe_t, maybe_or_else)
{
    zx::maybe_t<int> m{ 42 };

    auto m2 = m |= zx::maybe::or_else([]() { return zx::maybe_t<int>{}; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);

    zx::maybe_t<int> empty = zx::none;
    auto m3 = empty |= zx::maybe::or_else([]() { return zx::maybe_t<int>{ 100 }; });
    EXPECT_THAT(m3.has_value(), testing::IsTrue());
    EXPECT_THAT(*m3, 100);
}

TEST(maybe_t, maybe_or_else_void)
{
    zx::maybe_t<int> m{ 42 };

    bool called = false;
    auto m2 = m |= zx::maybe::or_else([&]() { called = true; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);
    EXPECT_FALSE(called);

    zx::maybe_t<int> empty = zx::none;
    called = false;
    auto m3 = empty |= zx::maybe::or_else([&]() { called = true; });
    EXPECT_THAT(m3.has_value(), testing::IsFalse());
    EXPECT_TRUE(called);
}

TEST(maybe_t, maybe_ref_or_else_void)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };

    bool called = false;
    auto m2 = m |= zx::maybe::or_else([&]() { called = true; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);
    EXPECT_FALSE(called);

    zx::maybe_t<int&> empty = zx::none;
    called = false;
    auto m3 = empty |= zx::maybe::or_else([&]() { called = true; });
    EXPECT_THAT(m3.has_value(), testing::IsFalse());
    EXPECT_TRUE(called);
}

TEST(maybe_t, maybe_ref_move_and_then)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };
    auto m2 = std::move(m) |= zx::maybe::and_then([](int& v) { return zx::maybe_t<std::string>{ std::to_string(v) }; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, "42");
}

TEST(maybe_t, maybe_move_and_then)
{
    zx::maybe_t<int> m{ 42 };
    auto m2 = std::move(m)
        |= zx::maybe::and_then([](int value) { return zx::maybe_t<std::string>{ std::to_string(value) }; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, "42");
}

TEST(maybe_t, maybe_ref_move_transform)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };
    auto m2 = std::move(m) |= zx::maybe::transform([](int& v) { return std::to_string(v); });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, "42");
}

TEST(maybe_t, maybe_move_transform)
{
    zx::maybe_t<int> m{ 42 };
    auto m2 = std::move(m) |= zx::maybe::transform([](int value) { return std::to_string(value); });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, "42");
}

TEST(maybe_t, maybe_move_value_or)
{
    zx::maybe_t<int> m{ 42 };
    EXPECT_THAT(std::move(m) |= zx::maybe::value_or(0), 42);

    zx::maybe_t<int> empty = zx::none;
    EXPECT_THAT(std::move(empty) |= zx::maybe::value_or(0), 0);
}

TEST(maybe_t, maybe_ref_move_value_or)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };
    EXPECT_THAT(std::move(m) |= zx::maybe::value_or(0), 42);

    zx::maybe_t<int&> empty = zx::none;
    EXPECT_THAT(std::move(empty) |= zx::maybe::value_or(0), 0);
}

TEST(maybe_t, maybe_move_no_value_access_throws)
{
    zx::maybe_t<int> m = zx::none;
    EXPECT_THAT(
        [&] { std::move(m).value(); }, testing::ThrowsMessage<zx::bad_maybe_access>(testing::HasSubstr("bad_maybe_access")));
}

TEST(maybe_t, maybe_ref_move_no_value_access_throws)
{
    zx::maybe_t<int&> m = zx::none;
    EXPECT_THAT(
        [&] { std::move(m).value(); }, testing::ThrowsMessage<zx::bad_maybe_access>(testing::HasSubstr("bad_maybe_access")));
}

TEST(maybe_t, maybe_ref_move_assignment_rebinds_the_reference)
{
    int value1 = 42;
    int value2 = 100;
    zx::maybe_t<int&> m1{ value1 };
    zx::maybe_t<int&> m2{ value2 };

    m1 = std::move(m2);
    EXPECT_THAT(m1.has_value(), testing::IsTrue());
    EXPECT_THAT(*m1, 100);
    EXPECT_THAT(value1, 42);
}

TEST(maybe_t, maybe_ref_move_assignment_to_none)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };

    m = zx::none;
    EXPECT_THAT(m.has_value(), testing::IsFalse());
    EXPECT_THAT(value, 42);
}

TEST(maybe_t, maybe_ref_move_assignment_from_none)
{
    zx::maybe_t<int&> m1 = zx::none;
    int value = 42;
    zx::maybe_t<int&> m2{ value };

    m1 = std::move(m2);
    EXPECT_THAT(m1.has_value(), testing::IsTrue());
    EXPECT_THAT(*m1, 42);
}

TEST(maybe_t, maybe_ref_move_filter)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };

    auto m2 = std::move(m) |= zx::maybe::filter([](int v) { return v == 42; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);
}

TEST(maybe_t, maybe_move_filter)
{
    zx::maybe_t<int> m{ 42 };

    auto m2 = std::move(m) |= zx::maybe::filter([](int v) { return v == 42; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);
}

TEST(maybe_t, maybe_ref_move_or_else)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };

    auto m2 = std::move(m) |= zx::maybe::or_else([]() { return zx::maybe_t<int&>{}; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);
}

TEST(maybe_t, maybe_move_or_else)
{
    zx::maybe_t<int> m{ 42 };

    auto m2 = std::move(m) |= zx::maybe::or_else([]() { return zx::maybe_t<int>{}; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);
}

TEST(maybe_t, maybe_ref_move_or_else_void)
{
    int value = 42;
    zx::maybe_t<int&> m{ value };

    bool called = false;
    auto m2 = std::move(m) |= zx::maybe::or_else([&]() { called = true; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);
    EXPECT_FALSE(called);
}

TEST(maybe_t, maybe_move_or_else_void)
{
    zx::maybe_t<int> m{ 42 };

    bool called = false;
    auto m2 = std::move(m) |= zx::maybe::or_else([&]() { called = true; });
    EXPECT_THAT(m2.has_value(), testing::IsTrue());
    EXPECT_THAT(*m2, 42);
    EXPECT_FALSE(called);
}

TEST(maybe_t, maybe_ref_filter_no_value)
{
    zx::maybe_t<int&> m = zx::none;

    auto m2 = m |= zx::maybe::filter([](int v) { return v == 42; });
    EXPECT_THAT(m2.has_value(), testing::IsFalse());
}

TEST(maybe_t, maybe_filter_no_value)
{
    zx::maybe_t<int> m = zx::none;

    auto m2 = m |= zx::maybe::filter([](int v) { return v == 42; });
    EXPECT_THAT(m2.has_value(), testing::IsFalse());
}

TEST(maybe_t, maybe_ref_move_filter_no_value)
{
    zx::maybe_t<int&> m = zx::none;

    auto m2 = std::move(m) |= zx::maybe::filter([](int v) { return v == 42; });
    EXPECT_THAT(m2.has_value(), testing::IsFalse());
}

TEST(maybe_t, maybe_move_filter_no_value)
{
    zx::maybe_t<int> m = zx::none;

    auto m2 = std::move(m) |= zx::maybe::filter([](int v) { return v == 42; });
    EXPECT_THAT(m2.has_value(), testing::IsFalse());
}
