FROM --platform=linux/amd64 node:22-bookworm-slim

ARG CODEX_VERSION=0.171.0
ARG PERMUTER_REVISION=8556c81d80d1c1af98a858c8f4dc951357f29139
RUN apt-get update && apt-get install -y --no-install-recommends \
      python3 python3-venv git ninja-build gcc binutils-powerpc-linux-gnu \
      ca-certificates curl unzip file gosu libc6-i386 ripgrep \
    && rm -rf /var/lib/apt/lists/* \
    && npm install -g @openai/codex@${CODEX_VERSION} \
    && useradd --create-home --uid 1001 runner \
    && mkdir -p /opt/factory /opt/permuter/repo /var/lib/vjoe /state /codex \
    && touch /var/lib/vjoe/project-root

# No game input, credentials, repository history or generated files in the image.
WORKDIR /opt/factory
COPY harness/ ./harness/
COPY tools/ ./tools/
COPY config/GVJE08/compiler.json ./config/GVJE08/compiler.json
COPY runner/entrypoint.sh /usr/local/bin/factory-entrypoint
COPY runner/codex.sh /usr/local/bin/factory-codex
COPY runner/preflight.py /opt/factory/runner/preflight.py
RUN git -C /opt/permuter/repo init \
    && git -C /opt/permuter/repo remote add origin https://github.com/simonlindholm/decomp-permuter.git \
    && git -C /opt/permuter/repo fetch --depth 1 origin ${PERMUTER_REVISION} \
    && git -C /opt/permuter/repo checkout --detach FETCH_HEAD \
    && python3 -m venv /opt/permuter/venv \
    && /opt/permuter/venv/bin/pip install --no-cache-dir toml==0.10.2 Levenshtein==0.27.1 \
    && python3 tools/download_tool.py dtk /opt/tool-cache/native-tools/dtk --tag v1.8.3 \
    && python3 tools/download_tool.py wibo /opt/tool-cache/native-tools/wibo --tag 1.0.0 \
    && python3 tools/download_tool.py compilers /opt/tool-cache/tools/compilers --tag 20251118 \
    && touch /opt/decomp-permuter-install.lock \
    && chown runner:runner /opt/decomp-permuter-install.lock \
    && chown -R runner:runner /opt/permuter \
    && chmod +x /usr/local/bin/factory-entrypoint /usr/local/bin/factory-codex \
    && mv /usr/local/bin/codex /usr/local/bin/codex-real \
    && mv /usr/local/bin/factory-codex /usr/local/bin/codex

ENV FACTORY_DEFER_REVIEW=1 CODEX_HOME=/codex DECOMP_PERMUTER_HOME=/opt/permuter PYTHONUNBUFFERED=1
ENTRYPOINT ["factory-entrypoint"]
CMD ["python3", "-u", "-m", "harness.runner"]
