#!/bin/bash -eu

BUILD_DIR=build

# Only configure if build directory doesn't exist or CMakeLists.txt is newer
if [ ! -d "$BUILD_DIR" ] || [ CMakeLists.txt -nt "$BUILD_DIR/CMakeCache.txt" ]; then
  echo "Configuring build..."
  cmake -B$BUILD_DIR -S. -G "Unix Makefiles" \
    -DCMAKE_BUILD_TYPE=Debug \
    -DCMAKE_CXX_FLAGS="-Wall -Wextra" \
    -DCMAKE_PREFIX_PATH="$HOME/Qt/6.10.0/gcc_64" \
    -DCMAKE_COLOR_DIAGNOSTICS=ON \
    -DCMAKE_CXX_FLAGS_INIT="-DQT_QML_DEBUG"
fi

cmake --build $BUILD_DIR --target all --parallel $(nproc)

export QT_LOGGING_RULES="qt.grpc.*.debug=true;qt.network.http2.*.debug=true"
$BUILD_DIR/apptest 2>&1 | tee -a app.log
