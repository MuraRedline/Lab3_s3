#!/bin/bash
set -eu
cd "$(dirname "$0")"
mkdir -p coverage
go test ./... -count=1 -coverpkg=./... -coverprofile=coverage/go.out
go tool cover -func=coverage/go.out | tail -1
go tool cover -html=coverage/go.out -o coverage/index.html
echo "HTML: coverage/index.html"
go test ./... -run='^$' -bench=. -benchmem -benchtime=200ms
