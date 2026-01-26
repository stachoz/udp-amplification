FROM ubuntu:14.04

RUN apt-get update && apt-get install -y ntp && \
    rm -rf /var/lib/apt/lists/*

COPY ntp.conf /etc/ntp.conf

EXPOSE 123/udp

ENTRYPOINT ["/usr/sbin/ntpd", "-n", "-g", "-c", "/etc/ntp.conf"]