cmake_minimum_required(VERSION 4.0)

project(starlight_windowing
    DESCRIPTION "Library containing windowing support for starlight"
    LANGUAGES CXX
    VERSION 1.0.7
)

# UndefinedBehaviorSanitizer (mirrors the superproject's STAR_ENABLE_UBSAN).
option(STAR_ENABLE_UBSAN "Enable UBSan" OFF)
if(STAR_ENABLE_UBSAN)
	if(NOT _star_ubsan_applied
			AND CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU"
			AND NOT CMAKE_CXX_SIMULATE_ID STREQUAL "MSVC")
		message("${PROJECT_NAME} - Enable UBSAN")
		add_compile_options(-fsanitize=undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
		add_link_options(-fsanitize=undefined)
		set(_star_ubsan_applied TRUE)
	elseif(NOT _star_ubsan_applied)
		message(STATUS "${PROJECT_NAME} - UBSan unavailable for ${CMAKE_CXX_COMPILER_ID} on this toolchain; skipping")
	endif()
endif()

find_package(starlight_common CONFIG REQUIRED)
if(NOT TARGET Starlight::starlight)
    # Fallback: when building windowing standalone, use the installed/config package
    find_package(starlight CONFIG REQUIRED)
endif()

set(VULKAN_VERSION "1.4.313.0")
find_package(Vulkan ${VULKAN_VERSION} REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)

set(${PROJECT_NAME}_HEADERS
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/GuiDefinition.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/policy/EngineMainLoopPolicy.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/policy/EngineInitPolicy.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/policy/EngineExitPolicy.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/context/WindowingContext.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/StarWindow.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/PresentationCommands.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/RenderingSurface.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/Keys.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/KeyStates.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/event/KeyPress.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/event/KeyRelease.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/event/MouseButton.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/event/MouseMovement.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/event/Scroll.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/event/RequestSwapChainFromService.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/policy/HandleMouseMovementPolicy.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/policy/HandleMouseButtonPolicy.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/policy/HandleKeyPressPolicy.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/InteractivityBus.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/BasicCamera.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/policy/HandleKeyReleasePolicy.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/service/SwapChainControllerService.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/service/EngineServicesFactory.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/IGuiCaptureState.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/command/CreateGui.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/service/GuiControllerService.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/Swapchain.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/SwapChainRenderPhase.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/SwapChainRenderPhaseProvider.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/policy/ListenForRequestForSwapChainPolicy.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/ui/ImGuiFactory.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/ui/InitImGuiVulkanBackend.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/ui/ImGuiRenderPhase.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/ui/ImGuiRenderPhaseProvider.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/ui/GuiInitializer.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/factory/GuiFactory.hpp
    ${CMAKE_CURRENT_SOURCE_DIR}/include/star_windowing/maker/MakeGui.hpp
)

set(${PROJECT_NAME}_SOURCES 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/policy/EngineMainLoopPolicy.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/policy/EngineInitPolicy.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/policy/EngineExitPolicy.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/context/WindowingContext.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/StarWindow.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/PresentationCommands.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/RenderingSurface.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/Keys.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/KeyStates.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/event/KeyPress.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/event/KeyRelease.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/event/MouseButton.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/event/MouseMovement.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/event/Scroll.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/event/RequestSwapChainFromService.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/policy/HandleMouseMovementPolicy.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/policy/HandleMouseButtonPolicy.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/policy/HandleKeyPressPolicy.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/policy/HandleKeyReleasePolicy.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/policy/ListenForRequestForSwapChainPolicy.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/InteractivityBus.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/BasicCamera.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/SwapChainRenderPhase.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/SwapChainRenderPhaseProvider.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/service/SwapChainControllerService.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/service/EngineServicesFactory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/service/GuiControllerService.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/command/CreateGui.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/Swapchain.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/ui/ImGuiFactory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/ui/ImGuiRenderPhase.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/ui/ImGuiRenderPhaseProvider.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/factory/GuiFactory.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/star_windowing/maker/MakeGui.cpp
)

add_library(${PROJECT_NAME} STATIC
    ${${PROJECT_NAME}_HEADERS}
    ${${PROJECT_NAME}_SOURCES}
)

target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_23)

if (MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
        /bigobj
        /Zc:__cplusplus
    )
endif()

if(COMMAND star_add_pch)
    star_add_pch(${PROJECT_NAME})
endif()
target_include_directories(${PROJECT_NAME}
    PUBLIC 
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
    Starlight::starlight
    starlight_common
    # ImGui is PUBLIC so application-side frame callbacks can emit ImGui widgets.
    imgui::imgui
    PRIVATE 
    glfw
    Vulkan::Vulkan
)

target_compile_definitions(${PROJECT_NAME} PRIVATE GLFW_INCLUDE_VULKAN)

add_library(Starlight::windowing ALIAS ${PROJECT_NAME})