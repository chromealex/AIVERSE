# Game server image. Build from the repository root:
#   docker build -f apps/server/Dockerfile -t nemi-server .
#   docker run -p 27015:27015/udp -p 27016:27016 -v rts-data:/srv/nemi/data nemi-server
FROM debian:bookworm-slim AS build
RUN apt-get update && apt-get install -y --no-install-recommends g++ cmake ninja-build python3 ca-certificates && rm -rf /var/lib/apt/lists/*
WORKDIR /src
COPY . .
# The sample games come from the package catalog (the repository carries none); the server finds them
# through "games" in server.json.
RUN python3 tools/pkg/fetch_templates.py --out /opt/nemi-templates --only skirmish,mushrooms \
 && chmod -R a+rX /opt/nemi-templates   # the package cache unpacks with owner-only folders; the server runs as nemi
RUN cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DNEMI_TEMPLATES_DIR=/opt/nemi-templates \
      -DNEMI_BUILD_CLIENT=OFF -DNEMI_BUILD_EDITOR=OFF -DNEMI_BUILD_TOOLS=OFF -DNEMI_BUILD_HEADLESS=OFF -DNEMI_BUILD_TESTS=OFF \
 && cmake --build build --target nemi_server

FROM debian:bookworm-slim
RUN useradd --system --home /srv/nemi nemi && mkdir -p /srv/nemi/data && chown nemi /srv/nemi/data
COPY --from=build /src/build/nemi_server /usr/local/bin/nemi_server
COPY apps/server/server.json /etc/nemi/server.json
# Game data is optional for the server; it only makes saved replays point at real files.
COPY --from=build /opt/nemi-templates /srv/nemi/templates
WORKDIR /srv/nemi
USER nemi
EXPOSE 27015/udp 27016/tcp
CMD ["nemi_server", "--config", "/etc/nemi/server.json", "--replays", "data/replays", "--ratings", "data/ratings.txt"]
