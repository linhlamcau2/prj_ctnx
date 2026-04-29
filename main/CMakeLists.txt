file(GLOB srcs
#   "uart/*.cpp"
#   "wifi/*.cpp"
    "lcd/*.c"
    "*.cpp"
    # "ui/*.c"
    # "ui/components/*.c"
    # "ui/screens/*.c"
    # "ui/images/*.c"
    "device/*.c"
    "device/*.cpp"
    "log/*.cpp"
    )

set(incs
    "."
    # "ui"
    # "ui/components"
    # "ui/screens"
    # "ui/images"
    "lcd"
    "device"
    "log"
    )

idf_component_register(SRCS "main.cpp" "${srcs}" 
	INCLUDE_DIRS "${incs}")
    # REQUIRES ui_gc9a01)

# littlefs_create_partition_image(storage ../spiffs_image FLASH_IN_PROJECT)
target_compile_options(${COMPONENT_LIB} PRIVATE "-std=gnu++17")

component_compile_options(-Wno-unused-variable -Wno-unused-function)
component_compile_options(-Wno-missing-field-initializers)
component_compile_options(-Wno-deprecated-declarations)
component_compile_options(-Wno-error=format= -Wno-format)
