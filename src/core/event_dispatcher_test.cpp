#include <catch2/catch_test_macros.hpp>
#include <unordered_map>

#include "event_dispatcher.h"

using namespace THREE;

int a = 0;
void MyListener(const Event &event)
{
    a++;
}

int b = 0;
void MyListener2(const Event &event)
{
    b++;
}

TEST_CASE("EventDispatcher constructor", "[EventDispatcher]")
{
    EventDispatcher e;
    REQUIRE(e.HasEventListener("test", MyListener) == false);
    REQUIRE(e.HasEventListener("test", MyListener2) == false);
}

TEST_CASE("EventDispatcher can register and query handlers", "[EventDispatcher]")
{
    EventDispatcher e;
    e.AddEventListener("test", MyListener);
    REQUIRE(e.HasEventListener("test", MyListener) == true);
    REQUIRE(e.HasEventListener("test", MyListener2) == false);
}

TEST_CASE("EventDispatcher can register and query multiple handlers", "[EventDispatcher]")
{
    EventDispatcher e;
    e.AddEventListener("test", MyListener);
    e.AddEventListener("test", MyListener2);
    REQUIRE(e.HasEventListener("test", MyListener) == true);
    REQUIRE(e.HasEventListener("test", MyListener2) == true);
}

TEST_CASE("EventDispatcher can delete handlers", "[EventDispatcher]")
{
    EventDispatcher e;
    e.AddEventListener("test", MyListener);
    REQUIRE(e.HasEventListener("test", MyListener) == true);
    e.RemoveEventListener("test", MyListener);
    REQUIRE(e.HasEventListener("test", MyListener) == false);
}

TEST_CASE("EventDispatcher remove can handle non-existent handlers", "[EventDispatcher]")
{
    EventDispatcher e;
    e.AddEventListener("test", MyListener);
    REQUIRE(e.HasEventListener("test", MyListener) == true);
    e.RemoveEventListener("test", MyListener2);
    REQUIRE(e.HasEventListener("test", MyListener) == true);
}

TEST_CASE("EventDispatcher can dispatch handler", "[EventDispatcher]")
{
    SECTION("test")
    {
        EventDispatcher e;
        e.AddEventListener("test", MyListener);
        e.DispatchEvent((Event){
            "test", {{"message", (void *)"Hello"}}});
        REQUIRE(a == 1);
        REQUIRE(b == 0);
    }

    // Cleanup
    a = 0;
    b = 0;
}

TEST_CASE("EventDispatcher can dispatch multiple handlers", "[EventDispatcher]")
{
    SECTION("test")
    {

        EventDispatcher e;
        e.AddEventListener("test", MyListener);
        e.AddEventListener("test", MyListener2);
        e.DispatchEvent((Event){
            "test", {{"message", (void *)"Hello"}}});
        REQUIRE(a == 1);
        REQUIRE(b == 1);
        e.DispatchEvent((Event){
            "test", {{"message", (void *)"Hello"}}});
        REQUIRE(a == 2);
        REQUIRE(b == 2);
    }

    // Cleanup
    a = 0;
    b = 0;
}

TEST_CASE("EventDispatcher can dispatch multiple handlers to multiple event types", "[EventDispatcher]")
{
    SECTION("test")
    {

        EventDispatcher e;
        e.AddEventListener("test", MyListener);
        e.AddEventListener("test2", MyListener2);
        e.DispatchEvent((Event){
            "test", {{"message", (void *)"Hello"}}});
        REQUIRE(a == 1);
        REQUIRE(b == 0);
        e.DispatchEvent((Event){
            "test2", {{"message", (void *)"Hello"}}});
        REQUIRE(a == 1);
        REQUIRE(b == 1);
    }

    // Cleanup
    a = 0;
    b = 0;
}
