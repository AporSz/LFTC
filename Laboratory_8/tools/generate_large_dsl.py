#!/usr/bin/env python3
"""
Laboratory 8 - Large Cloud Infrastructure DSL Program Generator
Generates syntactically valid, multi-scale .cloud.txt benchmark programs
exercising all grammar constructs while keeping unique symbols within
the Hash Table Symbol Table capacity (m = 101).
"""

import argparse
import os

HEADER = """process network;
process database { depends_on: network };
process api { depends_on: database };
process cache { depends_on: network };
group backend = [database, api, cache];

int max_retries = 5;
int retry_count = 0;
int current_load = 45;
int threshold = 80;
int num_nodes = 3;
int total_ops = 0;
int idx = 0;
boolean scaling_needed = false;
string cluster_name = "prod-east-1";
ip_address primary_ip = "10.0.0.1";
ip_address[3] node_ips;
process[3] services;
state current_state = RUNNING;

node_ips[0] = "10.0.0.10";
node_ips[1] = "10.0.0.11";
node_ips[2] = "10.0.0.12";
"""

# Each block has 75 lines and exercises every major grammar rule:
# try-catch, while, if-else, nested parens in conditions, switch-case-default,
# for loops (decl init & assign init), arithmetic precedence, array indexing, builtins.
BLOCK = """try {
    start(network);
    wait_seconds(3);
    ping_server(primary_ip);
    log_alert(cluster_name);
} catch {
    log_alert("retry");
    restart(network);
    wait_seconds(5);
}
current_load = (current_load + 10) * 2 / 3 - (retry_count % 5);
if ((current_load + retry_count) > threshold and (status(database) == RUNNING or autostart(api) == true)) {
    spin_up_instance(primary_ip);
    scaling_needed = true;
    total_ops = total_ops + 1;
} else {
    if (not (status(cache) == STOPPED)) {
        disable(cache);
        stop(cache);
    } else {
        enable(cache);
        start(cache);
    }
}
while (status(database) != RUNNING and retry_count < max_retries) {
    retry_count = retry_count + 1;
    wait_seconds(2);
}
switch (current_load % 3) {
    case 0:
        log_alert("ok");
        break;
    case 1:
        restart(api);
        break;
    case 2:
        kill_instance(primary_ip);
        break;
    default:
        log_alert("retry");
}
for (int i = 0; i < num_nodes; i = i + 1) {
    ping_server(node_ips[i]);
    if (status(services[i]) == ERROR) {
        restart(services[i]);
        break;
    }
    if (status(services[i]) == RUNNING) {
        continue;
    }
    start(services[i]);
}
for (idx = 0; idx < 2; node_ips[idx] = primary_ip) {
    idx = idx + 1;
}
current_state = status(api);
"""


def generate_program(blocks: int, out_path: str) -> tuple[int, int]:
    os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
    with open(out_path, "w", encoding="utf-8", newline="\n") as f:
        f.write(HEADER)
        f.write("\n")
        for _ in range(blocks):
            f.write(BLOCK)
    line_count = HEADER.count("\n") + 1 + blocks * BLOCK.count("\n")
    size_bytes = os.path.getsize(out_path)
    return line_count, size_bytes


def main():
    parser = argparse.ArgumentParser(description="Generate large Cloud DSL benchmark programs.")
    parser.add_argument("--blocks", type=int, required=True, help="Number of 56-line DSL blocks to emit.")
    parser.add_argument("--out", type=str, required=True, help="Output .cloud.txt file path.")
    args = parser.parse_args()

    lines, size = generate_program(args.blocks, args.out)
    print(f"Generated '{args.out}': {lines:,} lines ({size / (1024 * 1024):.2f} MB)")


if __name__ == "__main__":
    main()
