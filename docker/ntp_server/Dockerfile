FROM debian:bookworm-slim

RUN apt-get update && \
    apt-get install -y ntp iputils-ping && \
    rm -rf /var/lib/apt/lists/*

COPY ntp.conf /etc/ntp.conf

EXPOSE 123/udp

CMD ["/usr/sbin/ntpd", "-n", "-g", "-u", "ntp:ntp"]