import fs from "node:fs";
import readline from "node:readline";

const rl = readline.createInterface({
  input: fs.createReadStream("input", { encoding: "utf8" }),
  crlfDelay: Infinity,
});

let nodelist: Map<number, Set<number>> = new Map();
let len: number = 0;
let id: number[] = [];
let index: number[] = [];

function register(node: number) {
  if (nodelist.has(node)) return;

  nodelist.set(node, new Set());
  id[len] = node;
  index[node] = len;
  len++;
}

for await (const line of rl) {
  if (!line.trim()) continue;

  const [left, right] = line.split("-");
  const from = Number(left);

  register(from);

  for (const token of right.split(",")) {
    if (!token.trim()) continue;

    const to = Number(token);

    register(to);
    nodelist.get(from)!.add(to);
  }
}

const INF = 1 << 29;
const D = new Int32Array(len * len).fill(INF);

for (let i = 0; i < len; i++) {
  D[i * len + i] = 0;
}

for (const [from, values] of nodelist) {
  for (const to of values) {
    if (from === to) continue;

    D[index[from] * len + index[to]] = 1;
    D[index[to] * len + index[from]] = 1;
  }
}

function floydWarshall(D: Int32Array, n: number) {
  for (let k = 0; k < n; k++) {
    const kRow = k * n;
    for (let i = 0; i < n; i++) {
      const iRow = i * n;
      const dik = D[iRow + k];
      if (dik === INF) continue;
      for (let j = 0; j < n; j++) {
        const alt = dik + D[kRow + j];
        if (alt < D[iRow + j]) D[iRow + j] = alt;
      }
    }
  }
}

floydWarshall(D, len);

let best = 0;
let bestSum = Infinity;
for (let i = 0; i < len; i++) {
  let sum = 0;
  for (let j = 0; j < len; j++) sum += D[i * len + j];
  if (sum < bestSum) {
    bestSum = sum;
    best = i;
  }
}

console.log(id[best]);
