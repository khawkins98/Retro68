#include "Test.h"

// XCOFF weak definitions must start at their csect, even when adjacent
// csects differ in size. An end-relative address can put the second
// word of a guard on top of a four-byte locale facet ID.
volatile unsigned long guardWords[2] __attribute__((weak));
volatile unsigned long facetIndex __attribute__((weak));
volatile unsigned long otherIndex __attribute__((weak));

int main()
{
    guardWords[0] = 17;
    guardWords[1] = 1;
    facetIndex = 42;
    otherIndex = 23;
    TestLog(guardWords[0] == 17 && guardWords[1] == 1 && facetIndex == 42
            && otherIndex == 23 ? "OK" : "FAIL");
}
