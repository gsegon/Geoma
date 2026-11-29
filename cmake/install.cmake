include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(PACKAGE_INSTALL_DIR
        "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
)

set(PACKAGE_CONFIG_FILE
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
)

set(PACKAGE_VERSION_FILE
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
)

configure_package_config_file(
        "${CMAKE_CURRENT_LIST_DIR}/Config.cmake.in"
        "${PACKAGE_CONFIG_FILE}"
        INSTALL_DESTINATION "${PACKAGE_INSTALL_DIR}"
)

write_basic_package_version_file(
        "${PACKAGE_VERSION_FILE}"
        VERSION ${PROJECT_VERSION}
        COMPATIBILITY SameMajorVersion
        ARCH_INDEPENDENT
)

install(
        TARGETS geoma
        EXPORT ${PROJECT_NAME}Targets
        FILE_SET HEADERS DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)

install(
        EXPORT ${PROJECT_NAME}Targets
        NAMESPACE ${PROJECT_NAME}::
        DESTINATION "${PACKAGE_INSTALL_DIR}"
)

install(
        FILES
        "${PACKAGE_CONFIG_FILE}"
        "${PACKAGE_VERSION_FILE}"
        DESTINATION "${PACKAGE_INSTALL_DIR}"
)