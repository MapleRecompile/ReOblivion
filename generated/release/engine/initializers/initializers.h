#pragma once
extern "C" {
void reob_initialize(unsigned char* guest);
void reob_bind(unsigned char* guest);
unsigned reob_tls(unsigned char* guest, unsigned slot);
}
