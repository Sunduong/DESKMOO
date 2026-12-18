set(ui_export_dir "${CMAKE_CURRENT_LIST_DIR}/DESKMOO_UI")
include("${ui_export_dir}/file_list_gen.cmake")

set(home_background "${ui_export_dir}/images/home_background_data.c")
set(worker_base "${ui_export_dir}/images/worker_base_data.c")
list(REMOVE_ITEM LV_EDITOR_PROJECT_SOURCES "${home_background}" "${worker_base}")

idf_component_register(
    SRCS "deskmoo_ui_app.c" "scene/scene_animation.c" ${LV_EDITOR_PROJECT_SOURCES}
    INCLUDE_DIRS "."
    PRIV_INCLUDE_DIRS "${ui_export_dir}"
    PRIV_REQUIRES lvgl__lvgl menu
)

idf_build_get_property(python PYTHON)
set(packer "${CMAKE_CURRENT_LIST_DIR}/../tool/pack_home_rgb565.py")
set(home_layout "${ui_export_dir}/screens/screen_home.xml")
set(home_packed "${CMAKE_CURRENT_BINARY_DIR}/home_rgb565.c")
add_custom_command(
    OUTPUT "${home_packed}"
    COMMAND "${python}" "${packer}" "${home_background}" "${worker_base}" "${home_layout}" "${home_packed}"
    DEPENDS "${packer}" "${home_background}" "${worker_base}" "${home_layout}"
    COMMENT "Packing static Home layers as RGB565 for the LCD"
    VERBATIM
)
target_sources(${COMPONENT_LIB} PRIVATE "${home_packed}")
target_compile_definitions(${COMPONENT_LIB} PRIVATE LV_LVGL_H_INCLUDE_SIMPLE)
