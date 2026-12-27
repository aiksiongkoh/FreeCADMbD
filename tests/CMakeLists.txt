include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

if(MSVC)
    add_compile_options(/wd4251)

    option(
        gtest_force_shared_crt
        "Use shared (DLL) run-time lib even when Google Test is built as static lib."
        ON)
    option(gtest_disable_pthreads "Disable uses of pthreads in gtest." ON)

    set(Google_Tests_LIBS
        oldnames.lib
        debug msvcrtd.lib
        debug msvcprtd.lib
        optimized msvcrt.lib
        optimized msvcprt.lib
    )

    # Universal C runtime introduced in VS 2015 (cl version 19)
    if(NOT(CMAKE_CXX_COMPILER_VERSION VERSION_LESS "19"))
        list(APPEND Google_Tests_LIBS
            debug vcruntimed.lib
            debug ucrtd.lib
            debug concrtd.lib
            optimized vcruntime.lib
            optimized ucrt.lib
            optimized concrt.lib
        )
    endif()
endif()

if(WIN32)
    add_definitions(-D_USE_MATH_DEFINES)
endif(WIN32)


# Add test executables here
add_executable(test_run)
if(MSVC)
    # The numerical regression translation unit exceeds the ordinary COFF section limit.
    target_compile_options(test_run PRIVATE /bigobj)
endif()
target_include_directories(
	test_run PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../FreeCADMbD
)
target_sources(test_run
	PRIVATE
		${CMAKE_CURRENT_SOURCE_DIR}/test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/array_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/array_completion_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/array_nan_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/array_boundary_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/vector_clone_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/contact_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/spline_cam_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/asmt_marker_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/asmt_file_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/characteristic_dimensions_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/position_assembly_report_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/position_correction_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/scheduled_reconstruction_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/position_retry_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/position_assembly_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/bdf_estimator_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/motion_frequency_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/motion_spline_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/physical_time_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/force_torque_test.cpp
		${CMAKE_CURRENT_SOURCE_DIR}/symbolic_power_test.cpp
)
target_link_libraries(test_run
    gtest_main
    gmock_main
    ${Google_Tests_LIBS}
    FreeCADMbD
)

include(GoogleTest)
# discovers tests by asking the compiled test executable to enumerate its tests
set(CMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE POST_BUILD)

gtest_discover_tests(test_run)

# Opt-in numerical experiment driven by tools/check-quaternion-matrix.mjs.
add_executable(quaternion_audit EXCLUDE_FROM_ALL quaternion_audit.cpp)
target_include_directories(quaternion_audit PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../FreeCADMbD)
target_link_libraries(quaternion_audit PRIVATE FreeCADMbD)

