
if (NOT DEFINED NVS_DIR)
    set(NVS_DIR "${CMAKE_CURRENT_LIST_DIR}/lib/RPIPicoOnboardNVS")
endif()


add_library(nvs STATIC)

target_sources(nvs PUBLIC
	${NVS_DIR}/src/NVSOnboard.cpp
	)


# Add include directory
target_include_directories(nvs PUBLIC 
   ${NVS_DIR}/src
)

# Add the standard library to the build
target_link_libraries(nvs PUBLIC 
	pico_stdlib
	hardware_flash
	)

