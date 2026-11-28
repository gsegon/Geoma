include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(PACKAGE_INSTALL_DIR
        "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}"
)

set(PACKAGE_CONFIG_FILE
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
)

configure_package_config_file(
        ${CMAKE_CURRENT_LIST_DIR}/Config.cmake.in
        ${PACKAGE_CONFIG_FILE}
        INSTALL_DESTINATION ${PACKAGE_INSTALL_DIR}
)

install(
        TARGETS
            geoma
        EXPORT
            ${PROJECT_NAME}Targets
        ARCHIVE PUBLIC_HEADER DESTINATION
            ${CMAKE_INSTALL_INCLUDEDIR}
        INCLUDES DESTINATION
            include
        FILE_SET HEADERS DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
        EXPORT
            ${PROJECT_NAME}Targets
        DESTINATION
            ${CMAKE_INSTALL_LIBDIR}/cmake
        NAMESPACE
            Geoma::
)

install(
    FILES
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
    DESTINATION
        ${CMAKE_INSTALL_LIBDIR}/cmake
)




set(INSTALL_CMAKE_DIR "lib/cmake/${PROJECT_NAME}")

set(LIB_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR})


write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
        COMPATIBILITY AnyNewerVersion
)