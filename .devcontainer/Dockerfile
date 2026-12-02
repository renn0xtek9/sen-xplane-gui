FROM ubuntu:26.04

ENV DEBIAN_FRONTEND=noninteractive
ENV VENV_PATH=/opt/venv
ENV PATH="${VENV_PATH}/bin:/opt/cmake/bin:/home/ubuntu/.local/bin:${PATH}"

RUN apt-get update && apt-get install -y --no-install-recommends \
    bash-completion \
    build-essential \
    ca-certificates \
    clang-format \
    clang-tidy \
    clangd \
    curl \
    gcovr \
    gcc \
    g++ \
    wget \
    gdb \
    graphviz \
    git \
    libgmock-dev \
    libgtest-dev \
    locales \
    libspdlog-dev \
    ninja-build \
    openssh-client \
    pipx \
    pkg-config \
    python3 \
    python3-full \
    python3-pip \
    python3-venv \
    plantuml \
    qml6-module-qtquick \
    qml6-module-qtquick-controls \
    qml6-module-qtquick-layouts \
    qml6-module-qttest \
    qt6-base-dev \
    qt6-declarative-dev \
    qt6-declarative-dev-tools \
    qt6-tools-dev \
    qt6-tools-dev-tools \
    sudo \
    tar \
    xz-utils \
    libxext-dev \
    python3-dev \
    && rm -rf /var/lib/apt/lists/*

# Fix issues with locale
RUN sed -i 's/^# *en_US.UTF-8 UTF-8/en_US.UTF-8 UTF-8/' /etc/locale.gen \
    && locale-gen

ENV LANG=en_US.UTF-8
ENV LC_ALL=en_US.UTF-8

# Install Taskfile (https://taskfile.dev/docs/installation#apt)
RUN set -eux; \
    curl -1sLf 'https://dl.cloudsmith.io/public/task/task/setup.deb.sh' \
    -o /tmp/task-setup.deb.sh; \
    bash /tmp/task-setup.deb.sh; \
    rm /tmp/task-setup.deb.sh; \
    apt-get update; \
    apt-get install -y --no-install-recommends task; \
    task --version; \
    rm -rf /var/lib/apt/lists/*

# CMake 4.4.3    
RUN set -eux; \
    case "$(dpkg --print-architecture)" in \
    amd64) cmake_arch=x86_64 ;; \
    arm64) cmake_arch=aarch64 ;; \
    *) echo "Unsupported architecture: $(dpkg --print-architecture)" >&2; exit 1 ;; \
    esac; \
    archive="cmake-4.4.3-linux-${cmake_arch}.tar.gz"; \
    cd /tmp; \
    curl -fsSLO "https://cmake.org/files/v4.4/${archive}"; \
    curl -fsSLO https://cmake.org/files/v4.4/cmake-4.4.3-SHA-256.txt; \
    checksum="$(awk -v file="${archive}" '$2 == file { print $1 }' cmake-4.4.3-SHA-256.txt)"; \
    test -n "${checksum}"; \
    echo "${checksum}  ${archive}" | sha256sum --check -; \
    mkdir -p /opt/cmake; \
    tar -xzf "${archive}" --strip-components=1 -C /opt/cmake; \
    rm -f "${archive}" cmake-4.4.3-SHA-256.txt

ENV PATH="/usr/lib/qt6/bin:${PATH}"

RUN mkdir -p /tmp/user /tmp/.X11-unix \
    && chmod 1777 /tmp/user /tmp/.X11-unix

RUN set -eux; \
    test "$(dpkg --print-architecture)" = amd64; \
    archive=sen-0.6.0-x86_64-linux-gnu-12.4.0-release.tar.gz; \
    curl -fsSLo "/tmp/${archive}" \
    "https://github.com/airbus/sen/releases/download/0.6.0/${archive}"; \
    echo "f683a03532ab468e68c0288c225eed87eac6bca1b3282ed60540d1cd7574462e  /tmp/${archive}" \
    | sha256sum --check -; \
    mkdir -p /opt/sen/0.6.0; \
    tar -xzf "/tmp/${archive}" --strip-components=1 -C /opt/sen/0.6.0; \
    test -x /opt/sen/0.6.0/bin/sen; \
    rm -f "/tmp/${archive}"

ENV SEN_PREFIX="/opt/sen/0.6.0"
ENV PATH="${SEN_PREFIX}/bin:${PATH}"
ENV CMAKE_PREFIX_PATH="${SEN_PREFIX}/cmake"
ENV LD_LIBRARY_PATH="${SEN_PREFIX}/lib:${SEN_PREFIX}/bin"

RUN usermod -aG sudo ubuntu \
    && echo 'ubuntu ALL=(root) NOPASSWD:ALL' > /etc/sudoers.d/ubuntu \
    && chmod 0440 /etc/sudoers.d/ubuntu \
    && mkdir -p /home/ubuntu/.local/share/bash-completion/completions \
    && chown -R ubuntu:ubuntu /home/ubuntu/.local \
    && echo "if [ -f /usr/share/bash-completion/bash_completion ]; then . /usr/share/bash-completion/bash_completion; fi" >> /home/ubuntu/.bashrc \
    && echo "source /usr/share/bash-completion/completions/git 2>/dev/null || true" >> /home/ubuntu/.bashrc

# Install gh cli 
# Install GitHub CLI repository
RUN mkdir -p -m 755 /etc/apt/keyrings \
    && wget -nv -O /etc/apt/keyrings/githubcli-archive-keyring.gpg \
    https://cli.github.com/packages/githubcli-archive-keyring.gpg \
    && chmod go+r /etc/apt/keyrings/githubcli-archive-keyring.gpg \
    && echo "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/githubcli-archive-keyring.gpg] https://cli.github.com/packages stable main" \
    > /etc/apt/sources.list.d/github-cli.list

RUN apt-get update && apt-get install -y gh

# We use python3-pip instead of pipx to enable tools for all users
# (Remember that user on GitHub CI will be "root")
RUN python3 -m venv ${VENV_PATH}

RUN ${VENV_PATH}/bin/pip install --upgrade pip

RUN ${VENV_PATH}/bin/pip install --no-cache-dir \
    pre-commit 

# Debug build of Sen
RUN mkdir -p /opt/sen-debug
WORKDIR /opt/sen-debug
RUN git clone https://github.com/airbus/sen.git
WORKDIR /opt/sen-debug/sen
RUN git checkout 0.6.0
RUN chown -R ubuntu /opt/sen-debug
USER ubuntu
RUN pipx install 'conan>=2,<3'
ENV SEN_GCC_VERSION=15
RUN mkdir -p ~/.conan2/profiles
RUN conan config install -tf profiles .conan/profiles/sen_gcc
RUN cp ~/.conan2/profiles/sen_gcc ~/.conan2/profiles/sen_gcc_debug
RUN sed -i 's/build_type=Release/build_type=Debug/g' ~/.conan2/profiles/sen_gcc_debug
RUN sed -i 's/compiler.version=12/compiler.version=15/g' ~/.conan2/profiles/sen_gcc_debug
RUN conan install . --profile:all=sen_gcc_debug --build=missing
RUN cmake --preset conan-gcc-debug
RUN cmake --build build/gcc/Debug/ --parallel 4
RUN sudo mkdir -p $SEN_PREFIX-debug && sudo chown $(whoami) $SEN_PREFIX-debug
RUN cmake --install build/gcc/Debug --prefix $SEN_PREFIX-debug
WORKDIR /
USER root
