#pragma once

#include "common.hpp"

// Sends the console's Pretendo NEX principal ID and password to Protarium so self-hosted 3DS games can log it in
// (what the standalone Protarium Connect app did). Needs the Pretendo/Protarium friend account loaded and an Internet
// connection. Puts the outcome in mainStruct->errorString.
void connectProtariumAccount(MainStruct *mainStruct);
