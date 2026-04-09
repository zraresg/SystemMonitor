FROM debian:stable-slim AS build
RUN apt-get update && apt-get install -y g++ make
WORKDIR /app
COPY . .
RUN g++ -o agent main.cpp -Iinclude -pthread

FROM debian:stable-slim
WORKDIR /app
COPY --from=build /app/agent .
# Mount host's /proc to /host/proc
CMD ["./agent"]
