# Campus Help-Desk Queue Simulator

A small terminal simulation of a campus support desk. Requests are stored in a **priority-aware linked list**: higher-priority tickets are served first, while tickets with the same priority retain arrival order.

## Why this project is different

Instead of managing a familiar set of records, this project models a live queue. It demonstrates how a linked data structure can keep work ordered as requests arrive and leave.

## Features

- Create a support ticket with requester, topic and priority.
- Insert tickets in priority order while preserving FIFO order within a priority.
- Serve and remove the next ticket.
- View the current queue and a live priority breakdown.
- Append served-ticket events to \`served_tickets.log\`.

## Build and run

\`\`\`bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o campus-queue
./campus-queue
\`\`\`

## Concepts demonstrated

- Self-referential structures and pointers
- Dynamic memory allocation with \`calloc\` and \`free\`
- Linked-list insertion and deletion
- Stable priority queue behaviour
- File append operations and input validation

## Try it

1. Add a flexible-priority ticket.
2. Add a priority-support ticket.
3. Add a second priority-support ticket.
4. View the queue: the two priority tickets should remain in arrival order and appear before the flexible ticket.
5. Serve the next ticket and inspect the appended service log.

## Design notes and limitations

- Priority 1 is served before 2, and 2 before 3.
- Tickets are held in memory; the service log records completed tickets but does not restore pending tickets after restart.
- Ticket IDs restart when a new session begins.
- This is a learning simulation, not a production queue or real campus service.

## Project status

Prepared with AI assistance as a learning starter. Compile and test it, understand the linked-list operations, and make your own improvements before presenting it as completed personal work.
