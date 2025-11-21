# Set source files
set(SOURCES
    main.cpp
    mainwindow.cpp
    gamescene.cpp
    molesettings.cpp
)

set(HEADERS
    mainwindow.h
    gamescene.h
    molesettings.h
)

# Create executable
add_executable(WhackAMole ${SOURCES} ${HEADERS})

# Link Qt libraries
target_link_libraries(WhackAMole Qt5::Core Qt5::Widgets Qt5::Multimedia)

# Add resource file
target_sources(WhackAMole PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../resources/resources.qrc)

# Set properties
set_target_properties(WhackAMole PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

# Include directories
target_include_directories(WhackAMole PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Compiler specific settings
if(MSVC)
    target_compile_options(WhackAMole PRIVATE /W4)
else()
    target_compile_options(WhackAMole PRIVATE -Wall -Wextra)
endif()

# Installation
install(TARGETS WhackAMole
    RUNTIME DESTINATION bin
    BUNDLE DESTINATION .
    LIBRARY DESTINATION lib
)