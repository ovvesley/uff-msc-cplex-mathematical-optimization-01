FROM ubuntu:22.04

RUN apt-get update && \
    apt-get install -y wget build-essential g++ make && \
    rm -rf /var/lib/apt/lists/*

COPY cplex_studio2211.linux_x86_64.bin /tmp/cplex_studio2211.linux_x86_64.bin
COPY properties.properties /tmp/properties.properties

  
RUN cd /tmp && \
    chmod +x cplex_studio2211.linux_x86_64.bin && \
    mkdir -p /opt/IBM/ILOG && \
    cd /tmp && \
    ./cplex_studio2211.linux_x86_64.bin -f /tmp/properties.properties -i silent  && \
    rm cplex_studio2211.linux_x86_64.bin

ENV ILOG_CPLEX_PATH=/opt/IBM/ILOG/CPLEX_Studio2211/cplex
ENV LD_LIBRARY_PATH=$ILOG_CPLEX_PATH/lib/x86-64_linux/static_pic

WORKDIR /app
COPY . /app

RUN make || true

CMD ["/bin/bash"]