#pragma once

/// Reports whether the named condition held, and remembers any failure.
void expect(bool condition, const char* name);

bool anyExpectationFailed();
