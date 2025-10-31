cmake_minimum_required(VERSION 3.17)

project(kiosk VERSION 0.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS 
    Core
    Network
    Protobuf
    ProtobufWellKnownTypes
    Grpc
)

qt_standard_project_setup(REQUIRES 6.10)
message("ARJUN CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH}")

qt_add_protobuf(pbfiles
    GENERATE_PACKAGE_SUBFOLDERS
    PROTO_FILES
        ./greeter/v1/greeter_service.proto
    PROTO_INCLUDES
        ./greeter
)

qt_add_grpc(pbfiles CLIENT
    GENERATE_PACKAGE_SUBFOLDERS
    PROTO_FILES
        ./greeter/v1/greeter_service.proto
    PROTO_INCLUDES
        ./greeter
)

target_link_libraries(pbfiles PUBLIC Qt6::ProtobufWellKnownTypes)

qt_add_executable(apptest
    main.cpp
)

# including every subdirectory because : https://bugreports.qt.io/browse/QTBUG-101146
target_include_directories(apptest
  PRIVATE
    src
    ${CMAKE_BINARY_DIR}
)

target_link_libraries(apptest
    PRIVATE
    Qt6::Core
    Qt6::Network
    Qt6::Protobuf
    Qt6::Grpc
    pbfiles
)

target_compile_definitions(apptest PRIVATE
    $<$<CONFIG:Debug>:DEBUG_MODE>
    $<$<CONFIG:Release>:RELEASE_MODE>
    PROJECT_VERSION="${PROJECT_VERSION}"
)

include(GNUInstallDirs)
install(TARGETS apptest
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
