idf_component_register(
    SRCS "menu_frame.c" "menu_navbar_action.c" "menu_home_action.c"
         "menu_break_action.c" "menu_progress.c" "idle_screen.c"
    INCLUDE_DIRS "."
    PRIV_INCLUDE_DIRS "../DESKMOO_UI"
    REQUIRES lvgl__lvgl
    PRIV_REQUIRES encoder
)

target_compile_definitions(${COMPONENT_LIB} PRIVATE LV_LVGL_H_INCLUDE_SIMPLE)

# Pillow may be installed in the host Python instead of the ESP-IDF virtualenv.
idf_build_get_property(python PYTHON)
execute_process(COMMAND "${python}" -c "import PIL.Image" RESULT_VARIABLE pil_status ERROR_QUIET)
if(pil_status EQUAL 0)
    set(image_python "${python}")
else()
    get_filename_component(idf_python_dir "${python}" DIRECTORY)
    list(APPEND CMAKE_IGNORE_PATH "${idf_python_dir}")
    find_program(image_python NAMES python python3 REQUIRED)
endif()

set(packer "${CMAKE_CURRENT_LIST_DIR}/../../tool/pack_home_rgb565.py")
foreach(scene IN ITEMS stretch relax)
    set(background_png "${CMAKE_CURRENT_LIST_DIR}/../DESKMOO_UI/images/background/${scene}_background.png")
    set(background_packed "${CMAKE_CURRENT_BINARY_DIR}/${scene}_rgb565.c")
    add_custom_command(
        OUTPUT "${background_packed}"
        COMMAND "${image_python}" "${packer}" "${background_png}" "${background_packed}"
        DEPENDS "${packer}" "${background_png}"
        COMMENT "Packing ${scene} background as RGB565 for the LCD"
        VERBATIM
    )
    target_sources(${COMPONENT_LIB} PRIVATE "${background_packed}")
endforeach()

set(progress_dir "${CMAKE_CURRENT_LIST_DIR}/../DESKMOO_UI/images/progress_bar")
set(progress_packer "${CMAKE_CURRENT_LIST_DIR}/../../tool/pack_progress_bar.py")
set(progress_packed "${CMAKE_CURRENT_BINARY_DIR}/progress_frames.c")
foreach(percent RANGE 0 100 10)
    list(APPEND progress_pngs "${progress_dir}/${percent}.png")
endforeach()
add_custom_command(
    OUTPUT "${progress_packed}"
    COMMAND "${image_python}" "${progress_packer}" "${progress_dir}" "${progress_packed}"
    DEPENDS "${progress_packer}" ${progress_pngs}
    COMMENT "Packing shared countdown progress bar frames"
    VERBATIM
)
target_sources(${COMPONENT_LIB} PRIVATE "${progress_packed}")
