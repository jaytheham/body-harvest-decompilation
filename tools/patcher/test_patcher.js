// Checks a finished patcher page against the ROMs it was made from. Run from the repository root:
//
//     node tools/patcher/test_patcher.js "Super Body Harvest Patcher (v1).html" [built US ROM] [built EU ROM]
"use strict";
const fs = require("fs");
const crypto = require("crypto");

const [page, us = "build/bh.us.z64", eu = "build.eu/bh.eu.z64"] = process.argv.slice(2);
if (!page) {
	console.error("usage: node tools/patcher/test_patcher.js <page.html> [built US ROM] [built EU ROM]");
	process.exit(2);
}
const script = fs.readFileSync(page, "utf8").match(/<script>([\s\S]*)<\/script>/)[1];
const { makeRom, sha1 } = new Function(script + "\nreturn { makeRom, sha1 };")();

let failures = 0;
function check(name, passed, detail = "") {
	console.log(`${passed ? "pass" : "FAIL"}  ${name}${detail && ": " + detail}`);
	failures += passed ? 0 : 1;
}

function swapped(rom, size) {
	const copy = Buffer.from(rom);
	return new Uint8Array(size === 2 ? copy.swap16() : copy.swap32());
}

async function checkRejected(name, data) {
	try {
		await makeRom(data);
		check(name + " is refused", false);
	} catch (error) {
		// Anything but the page's own message is a crash, not a refusal.
		check(name + " is refused", error.constructor.name === "PatchError", error.message);
	}
}

async function main() {
	for (const length of [0, 1, 55, 56, 63, 64, 65, 119, 120, 1000]) {
		const data = crypto.randomBytes(length);
		check(`SHA-1 of ${length} bytes`, sha1(data) === crypto.createHash("sha1").update(data).digest("hex"));
	}
	for (const [version, label, built] of [["us", "NTSC", us], ["eu", "PAL", eu]]) {
		const base = new Uint8Array(fs.readFileSync(`baserom.${version}.z64`));
		const target = new Uint8Array(fs.readFileSync(built));
		for (const [order, rom] of [[".z64", base], [".v64", swapped(base, 2)], [".n64", swapped(base, 4)]]) {
			const { patched, fileName } = await makeRom(rom);
			check(`${version} ${order} gives the built ROM`,
				Buffer.compare(patched, target) === 0 && fileName.startsWith(`Super Body Harvest (${label}) (`), fileName);
		}
		const modified = base.slice();
		modified[5000000] ^= 1;
		await checkRejected(`${version} modified ROM`, modified);
		await checkRejected(`${version} cut-short ROM`, base.slice(0, 8000000));
		await checkRejected(`${version} already patched ROM`, target);
	}
	await checkRejected("zip file", Uint8Array.from([0x50, 0x4B, 3, 4]));
	await checkRejected("empty file", new Uint8Array(0));
	await checkRejected("other file", new Uint8Array(5000));
	console.log(failures ? `${failures} checks failed` : "All checks passed");
	process.exitCode = failures ? 1 : 0;
}

main();
