cmake_minimum_required(VERSION 3.20)
project(fsharp_compiler VERSION 0.1.0 LANGUAGES CXX)

# ============================================================================
# Стандарт C++ и настройки компилятора
# ============================================================================
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)  # Отключаем расширения компилятора (чистый стандарт)

# Экспорт compile_commands.json для инструментов (clangd, clang-tidy, iwyu)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ============================================================================
# Опции сборки (релизные оптимизации vs отладочная информация)
# ============================================================================
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    # -O0 -g -DDEBUG
    add_compile_definitions(DEBUG)
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    # -O3 -DNDEBUG
    add_compile_definitions(NDEBUG)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(-O3 -march=native -flto=auto)
    elseif(MSVC)
        add_compile_options(/O2 /GL)
    endif()
endif()

# ============================================================================
# Флаги компилятора для разных компиляторов
# ============================================================================
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    # Включаем все предупреждения + дополнительные проверки
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)
    add_compile_options(-Werror=return-type -Werror=uninitialized)
    
    # Отключаем конкретные надоедливые варнинги при необходимости:
    # add_compile_options(-Wno-unused-parameter)  # (раскомментировать если нужно)
    
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    add_compile_options(/W4 /WX /permissive- /Zc:__cplusplus /Zc:preprocessor)
    add_compile_options(/utf-8)  # Правильная поддержка UTF-8
endif()

# ============================================================================
# Санитайзеры (опционально, для отладки)
# ============================================================================
option(ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer" OFF)

if(ENABLE_ASAN AND (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang"))
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
    message(STATUS "AddressSanitizer enabled")
endif()

if(ENABLE_UBSAN AND (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang"))
    add_compile_options(-fsanitize=undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=undefined)
    message(STATUS "UndefinedBehaviorSanitizer enabled")
endif()

# ============================================================================
# Исполняемый файл (интерпретатор/компилятор)
# ============================================================================

file(GLOB SOURCES "src/*.cpp")

file(GLOB HEADERS "include/*.hpp")

add_executable(fsharp_compiler ${SOURCES} ${HEADERS})

# ============================================================================
# Пути к заголовкам
# ============================================================================
target_include_directories(fsharp_compiler PRIVATE include)

# Связывание с библиотеками (например, LLVM если нужен бэкенд)
target_link_libraries(fsharp_compiler PRIVATE LLVM)

# ============================================================================
# Тесты (минимальные)
# ============================================================================
enable_testing()
#add_executable(tests tests/test_lexer.cpp tests/test_parser.cpp)
#target_include_directories(tests PRIVATE include)
#target_link_libraries(tests STATIC fsharp_compiler)

#add_test(NAME lexer_tests COMMAND tests)
#add_test(NAME parser_tests COMMAND tests)

# ============================================================================
# Красивые сообщения о конфигурации
# ============================================================================
message(STATUS "=== Configuration Summary ===")
message(STATUS "Build type:        ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard:      ${CMAKE_CXX_STANDARD}")
message(STATUS "Compiler:          ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "Export commands:   ${CMAKE_EXPORT_COMPILE_COMMANDS}")
message(STATUS "AddressSanitizer:  ${ENABLE_ASAN}")
message(STATUS "UndefinedBehavior: ${ENABLE_UBSAN}")
message(STATUS "=============================")
