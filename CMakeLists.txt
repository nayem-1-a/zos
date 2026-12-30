cmake_minimum_required(VERSION 3.16)

project(ZOS VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

add_executable(zos-core
    src/core/main.cpp
    src/core/application.cpp
    src/core/desktop.cpp
    src/core/runtime.cpp
    src/core/service.cpp
    src/core/permission.cpp
    src/core/notification.cpp
    src/core/settings.cpp
    src/core/workspace.cpp
    src/core/focus.cpp
    src/hal/hardware.cpp
)

target_include_directories(zos-core PRIVATE
    src/core
    src/hal
)

if(MSVC)
    target_compile_options(zos-core PRIVATE /W4)
else()
    target_compile_options(zos-core PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()

install(TARGETS zos-core RUNTIME DESTINATION bin)

if(BUILD_TESTING)
    add_executable(zos-hardware-tests
        tests/hardware_test.cpp
        src/hal/hardware.cpp
    )

    target_include_directories(zos-hardware-tests PRIVATE
        src/core
        src/hal
    )

    if(MSVC)
        target_compile_options(zos-hardware-tests PRIVATE /W4)
    else()
        target_compile_options(zos-hardware-tests PRIVATE
            -Wall
            -Wextra
            -Wpedantic
        )
    endif()

    add_executable(zos-core-tests
        tests/application_test.cpp
        src/core/application.cpp
        src/core/runtime.cpp
        src/core/desktop.cpp
        src/hal/hardware.cpp
    )

    target_include_directories(zos-core-tests PRIVATE
        src/core
        src/hal
    )

    if(MSVC)
        target_compile_options(zos-core-tests PRIVATE /W4)
    else()
        target_compile_options(zos-core-tests PRIVATE
            -Wall
            -Wextra
            -Wpedantic
        )
    endif()

    add_executable(zos-service-tests
        tests/service_test.cpp
        src/core/service.cpp
    )

    target_include_directories(zos-service-tests PRIVATE src/core)

    if(MSVC)
        target_compile_options(zos-service-tests PRIVATE /W4)
    else()
        target_compile_options(zos-service-tests PRIVATE
            -Wall
            -Wextra
            -Wpedantic
        )
    endif()

    add_executable(zos-permission-tests
        tests/permission_test.cpp
        src/core/permission.cpp
    )
    target_include_directories(zos-permission-tests PRIVATE src/core)

    if(MSVC)
        target_compile_options(zos-permission-tests PRIVATE /W4)
    else()
        target_compile_options(zos-permission-tests PRIVATE
            -Wall
            -Wextra
            -Wpedantic
        )
    endif()

    add_test(NAME hardware COMMAND zos-hardware-tests)
    add_test(NAME core COMMAND zos-core-tests)
    add_test(NAME services COMMAND zos-service-tests)
    add_test(NAME permissions COMMAND zos-permission-tests)
    add_executable(zos-notification-tests
        tests/notification_test.cpp
        src/core/notification.cpp
    )
    target_include_directories(zos-notification-tests PRIVATE src/core)
    if(MSVC)
        target_compile_options(zos-notification-tests PRIVATE /W4)
    else()
        target_compile_options(zos-notification-tests PRIVATE
            -Wall
            -Wextra
            -Wpedantic
        )
    endif()
    add_test(NAME notifications COMMAND zos-notification-tests)

    add_executable(zos-settings-tests
        tests/settings_test.cpp
        src/core/settings.cpp
    )
    target_include_directories(zos-settings-tests PRIVATE src/core)
    if(MSVC)
        target_compile_options(zos-settings-tests PRIVATE /W4)
    else()
        target_compile_options(zos-settings-tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME settings COMMAND zos-settings-tests)

    add_executable(zos-workspace-tests
        tests/workspace_test.cpp
        src/core/workspace.cpp
    )
    target_include_directories(zos-workspace-tests PRIVATE src/core)
    if(MSVC)
        target_compile_options(zos-workspace-tests PRIVATE /W4)
    else()
        target_compile_options(zos-workspace-tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME workspaces COMMAND zos-workspace-tests)

    add_executable(zos-focus-tests
        tests/focus_test.cpp
        src/core/focus.cpp
    )
    target_include_directories(zos-focus-tests PRIVATE src/core)
    if(MSVC)
        target_compile_options(zos-focus-tests PRIVATE /W4)
    else()
        target_compile_options(zos-focus-tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME focus COMMAND zos-focus-tests)
endif()
