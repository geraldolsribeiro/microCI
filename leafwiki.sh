#!/usr/bin/env bash

docker run \
  --name leafwiki \
  --rm \
  -u $(id -u):$(id -g) \
  -p 8080:8080 \
  -v $(realpath docs):/app/data/root/ \
  -e LEAFWIKI_JWT_SECRET=your-secret \
  -e LEAFWIKI_ADMIN_PASSWORD=your-password \
  -e LEAFWIKI_ALLOW_INSECURE=true \
  ghcr.io/perber/leafwiki:latest

# WARNING: Enables HTTP by disabling Secure/HttpOnly cookies; for HTTPS deployments, omit this variable. HTTPS is the preferred method.
