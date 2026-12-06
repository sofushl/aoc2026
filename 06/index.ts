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
function floyd_warshall(W: number[][], n: number) {
  let D = W;

  for (let k = 0; k < n; k++) {
    for (let i = 0; i < n; i++) {
      for (let j = 0; j < n; j++) {
        D[i][j] = Math.min(D[i][j], D[i][k] + D[k][j]);
      }
    }
  }

  return D;
}

const matrix: number[][] = [];

for (let i = 0; i < len; i++) {
  matrix[i] = [];

  for (let j = 0; j < len; j++) {
    matrix[i][j] = i === j ? 0 : Infinity;
  }
}

for (const [from, values] of nodelist) {
  for (const to of values) {
    if (from === to) continue;

    matrix[index[from]][index[to]] = 1;
    matrix[index[to]][index[from]] = 1;
  }
}

const distances = floyd_warshall(matrix, len);

const sums = distances.map((row) => row.reduce((sum, distance) => sum + distance, 0));

const central = sums.indexOf(Math.min(...sums));
const answer = id[central];

console.log(answer);
