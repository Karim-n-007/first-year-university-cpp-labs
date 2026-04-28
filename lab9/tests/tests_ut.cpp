#include "gtest/gtest.h"
#include <iostream>
#include <cmath>
#include <sstream>
#include "scheduler.h"


TEST(SchedulerTestSuite, TestTaskWithMultipleDependencies) {
    TTaskScheduler scheduler;
    float a = 1;
    float b = -2;
    float c = 0;

    auto id1 = scheduler.add([](float a, float c) {return -4 * a * c;}, a, c);

    auto id2 = scheduler.add([](float b, float v) {return b * b + v;}, b, scheduler.getFutureResult<float>(id1));

    auto id3 = scheduler.add([](float b, float d) {return -b + std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));

    auto id4 = scheduler.add([](float b, float d) {return -b - std::sqrt(d);}, b, scheduler.getFutureResult<float>(id2));

    auto id5 = scheduler.add([](float a, float v) {return v / (2 * a);}, a, scheduler.getFutureResult<float>(id3));

    auto id6 = scheduler.add([](float a, float v) {return v / (2 * a);}, a, scheduler.getFutureResult<float>(id4));

    scheduler.executeAll();

    ASSERT_EQ(scheduler.getResult<float>(id6), 0);
}

TEST(SchedulerTestSuite, DefaultTaskTest) {
    TTaskScheduler scheduler;

    auto id = scheduler.add([](float a, float c) { return a * c / 10; }, 5, 10);
    ASSERT_EQ(scheduler.getResult<float>(id), 5);
}

TEST(SchedulerTestSuite, TestTaskWithoutDependencies) {
    TTaskScheduler scheduler;

    auto id = scheduler.add([]() { return 56; });
    ASSERT_EQ(scheduler.getResult<int>(id), 56);
}

TEST(SchedulerTestSuite, TestConcurrentExecutionOfIndependentTasks) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([]() { return 4 + 4; });
    auto id2 = scheduler.add([]() { return 6 + 6; });

    scheduler.executeAll();

    ASSERT_EQ(scheduler.getResult<int>(id1), 8);
    ASSERT_EQ(scheduler.getResult<int>(id2), 12);
}

TEST(SchedulerTestSuite, TestTaskWithMultipleArgumentsAndReturnValue) {
    TTaskScheduler scheduler;
    auto id = scheduler.add([](float x, float y) { return x * y; }, 5.0f, 6.0f);
    ASSERT_FLOAT_EQ(scheduler.getResult<float>(id), 30.0f);
}

TEST(SchedulerTestSuite, TestExecutionOfMultipleTasksWithDependencies) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([]() { return 5; });
    auto id2 = scheduler.add([](int a) { return a * 4; }, scheduler.getFutureResult<int>(id1));
    auto id3 = scheduler.add([](int a) { return a + 2; }, scheduler.getFutureResult<int>(id2));

    scheduler.executeAll();

    ASSERT_EQ(scheduler.getResult<int>(id3), 22);
}

TEST(SchedulerTestSuite, TestTaskWithNonStandardTypes) {
    TTaskScheduler scheduler;

    struct CustomType {
        int value;
    };

    auto id = scheduler.add([](CustomType obj) { return obj.value * 3; }, CustomType{12});  
    ASSERT_EQ(scheduler.getResult<int>(id), 36);
}

TEST(SchedulerTestSuite, TestTaskExecutionWithMultipleReturnTypes) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([]() { return 100; });
    auto id2 = scheduler.add([](int x) { return x - 10; }, 22);
    auto id3 = scheduler.add([](float x) { return x / 3.0f; }, 18.0f);

    ASSERT_EQ(scheduler.getResult<int>(id1), 100);
    ASSERT_EQ(scheduler.getResult<int>(id2), 12);
    ASSERT_FLOAT_EQ(scheduler.getResult<float>(id3), 6.0f);
}

TEST(SchedulerTestSuite, TestExecutionOfAllTasksIncludingDependencies) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](int a) { return a * 3; }, 5);
    auto id2 = scheduler.add([](int b) { return b + 10; }, scheduler.getFutureResult<int>(id1));
    auto id3 = scheduler.add([](int c) { return c - 2; }, scheduler.getFutureResult<int>(id2));

    scheduler.executeAll();
    ASSERT_EQ(scheduler.getResult<int>(id3), 23);
}

TEST(SchedulerTestSuite, TestDuplicateTaskResultsAreNotRecalculated) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([]() { return 25; });
    auto id2 = scheduler.add([&scheduler, id1]() { return scheduler.getResult<int>(id1) + 8; });

    ASSERT_EQ(scheduler.getResult<int>(id2), 33);
    ASSERT_EQ(scheduler.getResult<int>(id2), 33);
}

TEST(SchedulerTestSuite, TestTaskResultCaching) {
    TTaskScheduler scheduler;

    auto id1 = scheduler.add([](int a) { return a * 3; }, 7);
    auto id2 = scheduler.add([](int b) { return b + 14; }, scheduler.getFutureResult<int>(id1));

    ASSERT_EQ(scheduler.getResult<int>(id2), 35);
    ASSERT_EQ(scheduler.getResult<int>(id2), 35);
}

TEST(SchedulerTestSuite, TestTaskWithSingleArgument) {
    TTaskScheduler scheduler;
    auto id = scheduler.add([](int x) { return x * 15; }, 8);
    ASSERT_EQ(scheduler.getResult<int>(id), 120);
}

