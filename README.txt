Srodowisko: linux (wsl)

Kroki wykonania:
wejść w glowny folder

g++ -std=c++20 memcached_scanner.cpp -o scanner
stworzyć maszyny w docker:


docker rm -f $(docker ps -aq)

for i in {1..4}; do 
    docker run -d --name mem_vuln_$i memcached:1.5.12 -U 11211
done

for i in {1..2}; do 
    docker run -d --name mem_safe_$i memcached:latest
done

docker run -d --name noise_www nginx

docker inspect -f '{{.Name}} - {{range .NetworkSettings.Networks}}{{.IPAddress}}{{end}}' $(docker ps -aq)


wejść do sieci dockera

docker run -it --rm -v "$PWD":/app -w /app gcc:latest /bin/bash


uruchomić skaner na podanych adresach 

./scanner 172.17.0.2 172.17.0.8

UWAGA ZAKRES ADRESOW MOZE SIE ROZNIC


znaleźć na wyszukiwarce maszyny z memcahced
hunter:
https://hunter.how/list?searchValue=protocol%3D%3D%22memcached%22%20and%20protocol.transport%3D%3D%22tcp%22&timestamp=1768579020018