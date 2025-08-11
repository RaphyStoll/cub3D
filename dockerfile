FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive \
	DISPLAY=host.docker.internal:0

RUN apt-get update && \
    apt-get install -y --no-install-recommends \
        zsh \
        curl \
        build-essential \
        g++ \
        libstdc++6 \
        libxext-dev \
        libx11-dev \
        libbsd-dev \
        libgl1-mesa-dev \
        libxrandr-dev \
        libxi-dev \
        libxcursor-dev \
        libxinerama-dev \
        libxfixes-dev \
        xorg \
        git \
        make \
		cmake \
        gcc \
        clang \
        valgrind \
        pkg-config \
        tree \
        python3-pip \
        pulseaudio-utils \
        libpulse-dev \
        libasound2-dev && \
    pip3 install requests norminette && \
    sh -c "$(curl -fsSL https://raw.githubusercontent.com/ohmyzsh/ohmyzsh/master/tools/install.sh)" "" --unattended && \
    chsh -s $(which zsh) && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

RUN make fclean || true && make

RUN git config --global --add safe.directory /app

CMD ["zsh"]
