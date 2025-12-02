FROM alpine:latest
# Instalujemy standardowy serwer SNMP
RUN apk add --no-cache net-snmp
# Konfigurujemy go tak, żeby odpowiadał KAŻDEMU na hasło "public"
RUN echo "rocommunity public" > /etc/snmp/snmpd.conf
# Uruchamiamy w trybie foreground (-f) i logujemy na ekran (-L)
CMD ["snmpd", "-f", "-L", "-c", "/etc/snmp/snmpd.conf"]