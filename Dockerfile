FROM ubuntu:22.04 AS builder

RUN apt-get update && apt-get install -y \
    make g++ git curl zip \
    cppcheck clang-tidy \
    pkg-config \
    libgtest-dev \
    wget \
    && rm -rf /var/lib/apt/lists/*

# CMake 3.28 install (CMP0135 support साठी)
RUN wget -q https://github.com/Kitware/CMake/releases/download/v3.28.0/cmake-3.28.0-linux-x86_64.sh \
    && chmod +x cmake-3.28.0-linux-x86_64.sh \
    && ./cmake-3.28.0-linux-x86_64.sh --skip-license --prefix=/usr/local \
    && rm cmake-3.28.0-linux-x86_64.sh

RUN git clone https://github.com/microsoft/vcpkg.git /vcpkg && \
    /vcpkg/bootstrap-vcpkg.sh && \
    /vcpkg/vcpkg install gtest

WORKDIR /app

COPY CmakeLists.txt ./CMakeLists.txt
COPY src/ ./src/
COPY include/ ./include/
COPY tests/ ./tests/
COPY security/ ./security/

RUN cmake -S /app -B /app/build \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_TOOLCHAIN_FILE=/vcpkg/scripts/buildsystems/vcpkg.cmake

RUN cmake --build /app/build -j4

RUN cd /app/build && ctest --output-on-failure

RUN cmake --build /app/build --target regression_test

RUN cmake --build /app/build --target security_scan

RUN cmake --build /app/build --target clang_tidy

RUN cd /app/build && cpack

FROM ubuntu:22.04 AS runtime

WORKDIR /app

COPY --from=builder /app/build/stack_app .
COPY --from=builder /app/build/StackProject-1.0.0-Linux.zip .
COPY --from=builder /app/tests/regression/target ./tests/regression/target
COPY --from=builder /app/security ./security

CMD ["./stack_app"]