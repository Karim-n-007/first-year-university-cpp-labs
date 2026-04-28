add_executable(task_scheduler_ut
        tests_ut.cpp
)

target_link_libraries(task_scheduler_ut
        PRIVATE
        task_scheduler
        gtest_main
)

include(GoogleTest)
gtest_discover_tests(task_scheduler_ut)
