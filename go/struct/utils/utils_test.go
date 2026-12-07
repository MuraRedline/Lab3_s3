package utils

import (
	"testing"
)

func TestInStrok(t *testing.T) {
	if got := InStrok("  Q PRINT\n"); got != "Q PRINT" {
		t.Fatalf("InStrok = %q", got)
	}
}
