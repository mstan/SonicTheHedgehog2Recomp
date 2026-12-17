# Sonic 2 implementation tests belong to the game, never the shared engine.
set(S2_GAME "${CMAKE_CURRENT_LIST_DIR}/../game")
set(S2_TOOLS "${CMAKE_CURRENT_LIST_DIR}/../tools")
set(S2_SOUND_CORE "${RECOMP_ROOT}/runner/sound/smps")
set(S2_GENERATED_SOUND "${CMAKE_BINARY_DIR}/clone-input/sonic2")
get_target_property(S2_CLONE_PROGRAM_DIR SonicTheHedgehog2Recomp GENESIS_CLONE_PROGRAM_DIR)
get_target_property(S2_STATE_INCLUDE_DIR SonicTheHedgehog2Recomp GENESIS_STATE_INCLUDE_DIR)
include_directories("${S2_STATE_INCLUDE_DIR}" "${RECOMP_ROOT}/components/sonic")
include_directories("${S2_SOUND_CORE}" "${S2_GENERATED_SOUND}" "${S2_GAME}/music"
    "${CMAKE_BINARY_DIR}")

add_executable(sonic2_sound_assets_test runtime/sonic2_sound_assets_test.c
    "${S2_GAME}/sonic2_sound_assets.c" "${CMAKE_SOURCE_DIR}/recomp-ui/src/common/sha256.c")
target_include_directories(sonic2_sound_assets_test PRIVATE "${S2_GAME}" "${CMAKE_SOURCE_DIR}/recomp-ui/src/common")
target_compile_options(sonic2_sound_assets_test PRIVATE $<IF:$<C_COMPILER_ID:MSVC>,/UNDEBUG,-UNDEBUG>)
add_test(NAME sonic2_sound_assets COMMAND sonic2_sound_assets_test "${CMAKE_SOURCE_DIR}/game/sonic2.bin")
add_executable(sonic2_sound_driver_test runtime/sonic2_sound_driver_test.c
    "${S2_GAME}/sonic2_sound_driver.c" "${S2_GAME}/sonic2_sound_mods.c" "${S2_GAME}/sonic2_sound_assets.c"
    "${RUNNER_ROOT}/sound/clone_driver_runtime.c" "${S2_SOUND_CORE}/sonic3_sound_legacy.c"
    "${RUNNER_ROOT}/host_atomic_file.c" "${CMAKE_SOURCE_DIR}/recomp-ui/src/common/sha256.c")
target_compile_definitions(sonic2_sound_driver_test PRIVATE RECOMP_LAUNCHER=1 SDL_MAIN_HANDLED=1)
if(S2_CLONE_PROGRAM_DIR AND NOT S2_CLONE_PROGRAM_DIR STREQUAL "S2_CLONE_PROGRAM_DIR-NOTFOUND")
    target_compile_definitions(sonic2_sound_driver_test PRIVATE SONIC2_CLONE_DRIVER=1)
endif()
target_include_directories(sonic2_sound_driver_test PRIVATE "${S2_GAME}" "${RUNNER_ROOT}" "${RUNNER_ROOT}/include"
    "${RUNNER_ROOT}/external/superzazu" "${CMAKE_SOURCE_DIR}/recomp-ui/src" "${CMAKE_SOURCE_DIR}/recomp-ui/src/common")
target_link_libraries(sonic2_sound_driver_test PRIVATE SDL2::SDL2)
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/sound-fixtures")
add_test(NAME sonic2_sound_driver COMMAND sonic2_sound_driver_test "${CMAKE_SOURCE_DIR}/game/sonic2.bin"
    "${CMAKE_CURRENT_BINARY_DIR}/sound-fixtures/settings.ini")
if(WIN32)
    add_custom_command(TARGET sonic2_sound_driver_test POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:SDL2::SDL2> $<TARGET_FILE_DIR:sonic2_sound_driver_test>)
endif()

function(s2_test name)
    add_executable(${name}_test runtime/${name}_test.c ${ARGN})
    target_include_directories(${name}_test PRIVATE "${S2_GAME}" "${RUNNER_ROOT}" "${RUNNER_ROOT}/include")
    if(MSVC)
        target_compile_options(${name}_test PRIVATE /UNDEBUG)
    else()
        target_compile_options(${name}_test PRIVATE -UNDEBUG)
    endif()
    if(name STREQUAL "sonic2_resources")
        add_test(NAME ${name} COMMAND ${name}_test "${CMAKE_CURRENT_BINARY_DIR}/resource-test-absent.ini")
    else()
        add_test(NAME ${name} COMMAND ${name}_test)
    endif()
endfunction()

s2_test(sonic2_campaign "${S2_GAME}/sonic2_campaign.c" "${S2_GAME}/sonic2_campaign_store.c")
s2_test(sonic2_save_draw "${S2_GAME}/sonic2_campaign.c" "${S2_GAME}/sonic2_save_draw.c")
s2_test(sonic2_campaign_file "${S2_GAME}/sonic2_campaign.c" "${S2_GAME}/sonic2_campaign_store.c"
    "${S2_GAME}/sonic2_campaign_file.c" "${S2_GAME}/sonic2_party.c")
target_include_directories(sonic2_campaign_file_test PRIVATE "${RUNNER_ROOT}/external/superzazu")
s2_test(sonic2_party "${S2_GAME}/sonic2_party.c")
s2_test(sonic2_stage_layouts "${S2_GAME}/sonic2_stage_layouts.c")
s2_test(sonic2_options_netplay "${S2_GAME}/sonic2_party.c")
target_compile_definitions(sonic2_options_netplay_test PRIVATE GENESIS_HAS_RECOMP_NET=1)
target_include_directories(sonic2_options_netplay_test PRIVATE "${RUNNER_ROOT}/external/superzazu")
file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/party-fixtures")
set_tests_properties(sonic2_party PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/party-fixtures")
s2_test(sonic2_donor "${S2_GAME}/sonic2_donor_assets.c")
s2_test(sonic2_video "${RUNNER_ROOT}/video/genesis_vdp.c" "${S2_GAME}/sonic2_stage_layouts.c")
target_compile_definitions(sonic2_video_test PRIVATE GENESIS_HAS_RECOMP_NET=1 OWN_BACKEND=1)
target_include_directories(sonic2_video_test PRIVATE "${RUNNER_ROOT}/external/superzazu")
s2_test(sonic2_save_menu "${S2_GAME}/sonic2_campaign.c")
s2_test(sonic2_character "${S2_GAME}/sonic2_character.c" "${S2_GAME}/sonic2_shadow.c" "${S2_GAME}/sonic2_super.c")
s2_test(sonic2_super "${S2_GAME}/sonic2_super.c")
s2_test(sonic2_shadow "${S2_GAME}/sonic2_shadow.c" "${S2_GAME}/sonic2_character.c" "${S2_GAME}/sonic2_super.c")
s2_test(sonic2_mighty "${S2_GAME}/sonic2_mighty.c" "${S2_GAME}/sonic2_shadow_roster.c"
    "${S2_GAME}/sonic2_party.c" "${S2_GAME}/sonic2_super.c"
    "${S2_GAME}/sonic2_resources.c" "${S2_GAME}/sonic2_stage_layouts.c" "${S2_GAME}/sonic2_knuckles_ending.c" "${S2_GAME}/sonic2_donor_assets.c"
    "${S2_GAME}/sonic2_save_assets.c" "${S2_GAME}/sonic2_campaign.c"
    "${CMAKE_SOURCE_DIR}/recomp-ui/src/common/sha256.c")
target_include_directories(sonic2_mighty_test PRIVATE "${CMAKE_SOURCE_DIR}/recomp-ui/src/common")

if(EXISTS "${CMAKE_SOURCE_DIR}/recomp-ui/src/recomp_launcher.h")
    set(S2_SHA "${CMAKE_SOURCE_DIR}/recomp-ui/src/common/sha256.c")
    add_executable(sonic2_save_preview "${S2_TOOLS}/sonic2_save_preview.c"
        "${S2_GAME}/sonic2_campaign.c" "${S2_GAME}/sonic2_save_assets.c"
        "${S2_GAME}/sonic2_save_draw.c" "${S2_SHA}")
    add_executable(sonic2_donor_inspect "${S2_TOOLS}/sonic2_donor_inspect.c"
        "${S2_GAME}/sonic2_donor_assets.c" "${S2_SHA}")
    foreach(tool sonic2_save_preview sonic2_donor_inspect)
        target_include_directories(${tool} PRIVATE "${S2_GAME}" "${RUNNER_ROOT}"
            "${RUNNER_ROOT}/video" "${CMAKE_SOURCE_DIR}/recomp-ui/src/common")
    endforeach()
    s2_test(sonic2_resources "${S2_GAME}/sonic2_party.c" "${S2_GAME}/sonic2_campaign.c"
        "${S2_GAME}/sonic2_campaign_store.c" "${S2_GAME}/sonic2_campaign_file.c"
        "${S2_GAME}/sonic2_resources.c" "${S2_GAME}/sonic2_stage_layouts.c" "${S2_GAME}/sonic2_knuckles_ending.c" "${S2_GAME}/sonic2_save_assets.c"
        "${S2_GAME}/sonic2_donor_assets.c" "${S2_GAME}/sonic2_mods.c" "${S2_SHA}")
    target_compile_definitions(sonic2_resources_test PRIVATE RECOMP_LAUNCHER=1 GENESIS_HAS_RECOMP_NET=1)
    target_include_directories(sonic2_resources_test PRIVATE
        "${CMAKE_SOURCE_DIR}/recomp-ui/src" "${CMAKE_SOURCE_DIR}/recomp-ui/src/common"
        "${RUNNER_ROOT}/external/superzazu")
endif()

# Existing music-import/VGM case previously declared in the title root.
add_executable(sonic2_music_test runtime/sonic2_music_test.c
    "${S2_GAME}/music/sonic2_music.c" "${S2_GAME}/music/sonic2_music_mods.c"
    "${S2_GAME}/music/sonic2_music_assets.c" "${S2_GAME}/music/sonic2_cd_themes.c"
    "${S2_GAME}/music/sonic2_custom_music.c" "${S2_GAME}/music/sonic2_music_import.c"
    "${S2_GAME}/music/sonic2_vgm.c" "${S2_GAME}/music/sonic2_vgm_fm.cpp"
    "${S2_GAME}/music/sonic2_vgm_psg.c" "${S2_GAME}/music/sonic2_sound_profile.c"
    "${RUNNER_ROOT}/external/ymfm/src/ymfm_opn.cpp"
    "${RUNNER_ROOT}/external/ymfm/src/ymfm_ssg.cpp"
    "${RUNNER_ROOT}/external/ymfm/src/ymfm_adpcm.cpp"
    "${RUNNER_ROOT}/external/ymfm/src/ymfm_pcm.cpp"
    "${S2_SOUND_CORE}/sonic3_sound_assets.c" "${S2_SOUND_CORE}/sonic3_sound_legacy.c"
    "${S2_SOUND_CORE}/sonic3_sound_sequences.c" "${S2_SOUND_CORE}/sonic3_sound_pcm.c"
    "${S2_SOUND_CORE}/sonic3_prototype_pcm.c" "${S2_GAME}/sonic2_sound_assets.c"
    "${RUNNER_ROOT}/sound/clone_driver_runtime.c"
    "${RUNNER_ROOT}/host_atomic_file.c" "${CMAKE_SOURCE_DIR}/recomp-ui/src/common/sha256.c")
target_include_directories(sonic2_music_test PRIVATE "${S2_GAME}" "${S2_GAME}/music"
    "${RUNNER_ROOT}" "${RUNNER_ROOT}/include" "${RUNNER_ROOT}/video" "${RUNNER_ROOT}/audio"
    "${RUNNER_ROOT}/external/ymfm/src" "${RUNNER_ROOT}/external/superzazu"
    "${RUNNER_ROOT}/external/clowncommon" "${CMAKE_SOURCE_DIR}/recomp-ui/src"
    "${CMAKE_SOURCE_DIR}/recomp-ui/src/common")
target_compile_definitions(sonic2_music_test PRIVATE SDL_MAIN_HANDLED=1 RECOMP_LAUNCHER=1)
if(S2_CLONE_PROGRAM_DIR AND NOT S2_CLONE_PROGRAM_DIR STREQUAL "S2_CLONE_PROGRAM_DIR-NOTFOUND")
    target_compile_definitions(sonic2_music_test PRIVATE SONIC2_MUSIC_DRIVER=1)
endif()
target_link_libraries(sonic2_music_test PRIVATE SDL2::SDL2 sega-psg::core)
include("${RECOMP_ROOT}/cmake/GenesisCustomMusic.cmake")
genesisrecomp_link_custom_music(sonic2_music_test)
if(WIN32)
    add_custom_command(TARGET sonic2_music_test POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -E copy_if_different
            "$<TARGET_FILE:SDL2::SDL2>" "$<TARGET_FILE_DIR:sonic2_music_test>" VERBATIM)
endif()
add_test(NAME sonic2_vgm_dac COMMAND sonic2_music_test --vgm-dac)

# These utilities compile the same import code as the game.
foreach(importer sonic2_sound_assets_test sonic2_sound_driver_test sonic2_mighty_test
                 sonic2_save_preview sonic2_resources_test sonic2_music_test)
    if(TARGET ${importer})
        target_include_directories(${importer} PRIVATE "${RUNNER_ROOT}/include")
        target_link_libraries(${importer} PRIVATE recomp-compression::static)
    endif()
endforeach()
