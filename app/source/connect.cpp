#include "connect.hpp"

#include <cstdio>
#include <cstring>

#include "root_ca.h"

// Override at build time with: make REGISTER_URL=https://your.server/protarium-connect/register
#ifndef REGISTER_URL
#define REGISTER_URL "https://account.protarium.online/protarium-connect/register"
#endif
#define PASSWORD_SIZE 0x80

static void say(MainStruct *mainStruct, const char *what, Result res)
{
	snprintf(mainStruct->errorString, sizeof(mainStruct->errorString), "Protarium connect: %s (%08lX)", what, res);
}

void connectProtariumAccount(MainStruct *mainStruct)
{
	mainStruct->errorString[0] = 0;

	if (mainStruct->currentAccount == Network::Nintendo) {
		snprintf(mainStruct->errorString, sizeof(mainStruct->errorString), "Select Pretendo or Protarium first, reboot, then open the Friends List online and come back.");
		return;
	}

	char pid_str[16] = {0};
	char password[PASSWORD_SIZE] = {0};
	FriendKey key = {0};
	httpcContext ctx;
	bool http_ready = false, ctx_open = false;
	Result res = 0;

	// Nimbus already opened the friends service with libctru's default (the admin one), which can read the NEX password
	res = FRD_GetMyFriendKey(&key);
	if (R_FAILED(res) || key.principalId == 0) {
		say(mainStruct, "no friend ID yet, open the Friends List online first", res);
		goto out;
	}

	res = FRD_GetMyPassword(password, sizeof(password));
	password[PASSWORD_SIZE - 1] = '\0';
	if (R_FAILED(res) || password[0] == '\0') {
		say(mainStruct, "NEX secret unavailable", res);
		goto out;
	}

	snprintf(pid_str, sizeof(pid_str), "%lu", key.principalId);

	res = httpcInit(0x2000);
	if (R_FAILED(res)) { say(mainStruct, "HTTP init failed", res); goto out; }
	http_ready = true;

	res = httpcOpenContext(&ctx, HTTPC_METHOD_POST, REGISTER_URL, 1);
	if (R_FAILED(res)) { say(mainStruct, "HTTPS open failed", res); goto out; }
	ctx_open = true;

	res = httpcAddTrustedRootCA(&ctx, root_ca_der, sizeof(root_ca_der));
	if (R_FAILED(res)) { say(mainStruct, "TLS certificate setup failed", res); goto out; }

	res = httpcAddPostDataAscii(&ctx, "pid", pid_str);
	if (R_FAILED(res)) { say(mainStruct, "PID form failed", res); goto out; }

	res = httpcAddPostDataAscii(&ctx, "password", password);
	if (R_FAILED(res)) { say(mainStruct, "secret form failed", res); goto out; }

	res = httpcBeginRequest(&ctx);
	if (R_FAILED(res)) {
		say(mainStruct, res == 0xD8A0A046 ? "cannot reach the server, check the Wi-Fi and its DNS" : "request failed", res);
		goto out;
	}

	{
		u32 status = 0;
		res = httpcGetResponseStatusCode(&ctx, &status);
		if (R_FAILED(res)) {
			say(mainStruct, "response failed", res);
		} else if (status == 200) {
			snprintf(mainStruct->errorString, sizeof(mainStruct->errorString), "Account connected to Protarium (PID %s).", pid_str);
		} else {
			snprintf(mainStruct->errorString, sizeof(mainStruct->errorString), "Protarium connect: server refused it (HTTP %lu)", status);
		}
	}

out:
	memset(password, 0, sizeof(password)); // do not leave the secret on the stack
	if (ctx_open) httpcCloseContext(&ctx);
	if (http_ready) httpcExit();
}
