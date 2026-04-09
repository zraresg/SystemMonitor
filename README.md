# System Resource Monitor

A full-stack project showcasing C++, C#/.NET, SQL, Node.js, and Docker.

## Components
- **C++ Agent**: Gathers CPU and Memory metrics from the host `/proc` filesystem and sends them to the backend.
- **.NET API**: An ASP.NET Core 10 Web API that receives metrics and stores them in PostgreSQL.
- **PostgreSQL**: Stores time-series data of system metrics.
- **Node.js UI**: A web dashboard that visualizes real-time metrics using Chart.js.

## How to Run

1. **Prerequisites**: Ensure you have [Docker](https://docs.docker.com/get-docker/) and [Docker Compose](https://docs.docker.com/compose/install/) installed.
2. **Build and Start**:
   ```bash
   docker-compose up --build
   ```
3. **Access the UI**: Open your browser and navigate to `http://localhost:3000`.
4. **API Endpoints**:
   - `GET http://localhost:8080/api/metrics`: Retrieve recent metrics.

## Architecture
- The **C++ Agent** uses `cpp-httplib` and `nlohmann/json` (header-only) for communication.
- The **.NET API** uses Entity Framework Core with the `Npgsql` provider.
- **Docker Compose** orchestrates the networking and volume mounts (mounting `/proc` as read-only for the agent).
