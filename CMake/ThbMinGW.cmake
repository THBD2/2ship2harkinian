# Included only by mm/CMakeLists.txt for the MinGW game target.
# Macros preserve the directory scope of the imported dependencies and
# CMAKE_CXX_STANDARD_LIBRARIES. Call these at the original link setup points.
macro(thb_mingw_dependencies target)
    # main.c defines a standard main() for GCC.
    target_compile_definitions(${target} PRIVATE SDL_MAIN_HANDLED)
    find_package(glfw3 CONFIG REQUIRED)
    find_package(SDL2 CONFIG REQUIRED)
    pkg_check_modules(THB_AUDIO REQUIRED IMPORTED_TARGET
        vorbisfile vorbisenc vorbis opusfile opus ogg)
    set(ADDITIONAL_LIBRARY_DEPENDENCIES
        libultraship ZAPDLib SDL2::SDL2 glfw PkgConfig::THB_AUDIO
        glu32 opengl32 winmm imm32 version setupapi ws2_32 shell32
        ole32 oleaut32 uuid comdlg32 gdi32 user32 advapi32)
endmacro()

macro(thb_mingw_windows_imports target)
    include(CheckCSourceCompiles)
    include(CMakePushCheckState)
    cmake_push_check_state(RESET)
    set(CMAKE_REQUIRED_LIBRARIES ksuser ksguid)
    check_c_source_compiles([=[
        #include <guiddef.h>
        extern const GUID KSDATAFORMAT_SUBTYPE_PCM;
        int main(void) { return (int)KSDATAFORMAT_SUBTYPE_PCM.Data1; }
    ]=] THB_MINGW_HAS_PCM_GUID)
    cmake_pop_check_state()

    # Keep Windows imports after the static ImGui and libultraship archives.
    string(APPEND CMAKE_CXX_STANDARD_LIBRARIES " -ldbghelp -ld3dcompiler -ldwmapi")
    if(THB_MINGW_HAS_PCM_GUID)
        string(APPEND CMAKE_CXX_STANDARD_LIBRARIES " -lksuser -lksguid")
        message(STATUS "THB: using MinGW PCM GUID")
    else()
        # Some MinGW archives omit the WAVE_FORMAT_PCM subtype. Define only that GUID.
        set(thb_pcm_file "${CMAKE_CURRENT_BINARY_DIR}/thb_pcm_guid.c")
        file(CONFIGURE OUTPUT "${thb_pcm_file}" CONTENT [=[
#include <guiddef.h>
const GUID KSDATAFORMAT_SUBTYPE_PCM = {
    0x00000001, 0x0000, 0x0010, {0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71}
};
]=] @ONLY)
        target_sources(${target} PRIVATE "${thb_pcm_file}")
        unset(thb_pcm_file)
        message(STATUS "THB: using local PCM GUID")
    endif()
endmacro()
