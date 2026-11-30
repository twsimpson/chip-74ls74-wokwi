FROM twsimpson/wasi-sdk-sysroot:latest

# Install general build tools
RUN apt-get update && export DEBIAN_FRONTEND=noninteractive && apt-get -y \
      install --no-install-recommends git make ninja-build cmake wget sudo \
      build-essential autoconf autogen automake libtool python3 pipx \
    && rm -rf /var/lib/apt/lists/*

# Install Wokwi CLI tool
RUN wget -O /usr/bin/wokwi-cli https://github.com/wokwi/wokwi-cli/releases/download/v0.29.1/wokwi-cli-linuxstatic-x64 && \
    chmod 0755 /usr/bin/wokwi-cli

# Remove default "ubuntu" user
RUN id "ubuntu" 2>/dev/null && userdel -f -r ubuntu

# Create non-root user
ARG USERNAME=vscode

RUN groupadd ${USERNAME} && useradd -g ${USERNAME} -m ${USERNAME}

# Add non-root user to sudo file
RUN mkdir -p /etc/sudoers.d && \
    echo "${USERNAME} ALL=(root) NOPASSWD:ALL" >> /etc/sudoers.d/${USERNAME} && \
    chmod 0440 /etc/sudoers.d/${USERNAME}

USER vscode

# Install mpremote
RUN pipx install mpremote && mkdir -p /home/${USERNAME}/.config/mpremote && \
    echo 'commands={"wokwi": "connect port:rfc2217://localhost:4000"}' > \
        /home/${USERNAME}/.config/mpremote/config.py
