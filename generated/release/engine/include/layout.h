#pragma once
#define GUEST_SIZE 1073741824u
#define GUEST_HEAP_BASE 0x09000000u
static constexpr unsigned image_base=4194304u, image_size=7704576u, image_entry=9847228u;
static constexpr unsigned stub_base=12582912u, stub_end=stub_base+3632u;
static constexpr unsigned return_sentinel=0x20000u;
