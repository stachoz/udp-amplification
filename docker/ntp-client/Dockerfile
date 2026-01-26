FROM debian:bullseye-slim

RUN apt-get update && \
    apt-get install -y \
    ntpdate \
    ntp \
    iputils-ping && \
    rm -rf /var/lib/apt/lists/*


ENTRYPOINT ["/bin/bash"]
