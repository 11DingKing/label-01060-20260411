# 多阶段构建 - 支持 ARM 和 X86
FROM --platform=$BUILDPLATFORM debian:bookworm-slim AS builder

# 安装编译工具
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    && rm -rf /var/lib/apt/lists/*

# 复制源码
WORKDIR /app
COPY . .

# 编译
RUN mkdir -p build && cd build && \
    cmake .. -DCMAKE_BUILD_TYPE=Release && \
    make -j$(nproc)

# 运行阶段
FROM debian:bookworm-slim

# 安装运行时依赖
RUN apt-get update && apt-get install -y \
    libstdc++6 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# 复制编译产物
COPY --from=builder /app/build/roguelike /app/roguelike

# 设置终端
ENV TERM=xterm-256color

# 运行游戏
CMD ["./roguelike"]
