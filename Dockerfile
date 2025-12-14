# -------- Stage 1: Build --------
FROM gcc:13 AS builder

# Install build tools
RUN apt-get update && apt-get install -y cmake make

# Set working directory
WORKDIR /app

# Copy source code
COPY . .

# Build using CMake
RUN mkdir -p build && cd build && cmake .. && make -j$(nproc)

# -------- Stage 2: Runtime --------
FROM gcc:13

# Install standard C++ runtime
RUN apt-get update && apt-get install -y libstdc++6 libgcc-s1 && rm -rf /var/lib/apt/lists/*

# Set working directory
WORKDIR /app

# Copy only the compiled binary
COPY --from=builder /app/build/OrderManagement .

# Create logs directory
RUN mkdir -p /app/logs

# Mountable logs folder
VOLUME ["/app/logs"]

# Expose port
EXPOSE 8080

# Run your server
CMD ["./OrderManagement"]