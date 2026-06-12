set(CONFIG_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/libmonotime)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/libmonotimeConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/libmonotimeConfig.cmake"
    INSTALL_DESTINATION ${CONFIG_INSTALL_DIR}
)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/libmonotimeConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY ${VERSION_CHECK_METHOD}
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/libmonotimeConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/libmonotimeConfigVersion.cmake"
    DESTINATION ${CONFIG_INSTALL_DIR}
)