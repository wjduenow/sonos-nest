# One Dockerfile, two uses:
#  * standalone  — `docker compose up` / `docker build .`
#  * HA add-on   — the Supervisor builds this on-device
# Entry is run.sh either way: it translates HA add-on options (/data/options.json) to env when
# present, and is a plain uvicorn launcher when not. No registry / prebuilt image required.
# Name the image here: the Supervisor no longer reads build.yaml and would pass its own base.
FROM python:3.12-slim-bookworm

WORKDIR /app

COPY requirements.txt .
RUN pip install --no-cache-dir -r requirements.txt

COPY app ./app
COPY run.sh /run.sh
RUN chmod +x /run.sh

ENV DATA_DIR=/data
ENV PORT=8000
VOLUME ["/data"]
EXPOSE 8000

# mDNS needs host networking (compose network_mode: host / add-on host_network: true) — the
# published port only matters for the dashboard when NOT on host networking.
CMD ["/run.sh"]
