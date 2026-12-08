package main

import "testing"

func TestGreet(t *testing.T) {
	want := "Hello, world!"
	if got := greet("world"); got != want {
		t.Errorf("greet(world) = %q, want %q", got, want)
	}
}
