
#include <stdio.h>
#include <stdint.h>

#define MAC_ADDR_LEN 6
#define MAX_MAC_ENTRIES 10
#define MAX_PORTS 4

/* Access-port VLAN configuration.
   Port 1 and 2 belong to VLAN 10.
   Port 3 and 4 belong to VLAN 20.
   Index 0 is unused. */
static const uint16_t port_vlan[MAX_PORTS + 1] = {
    0, 10, 10, 20, 20
};

/* Represents the information needed from an Ethernet frame. */
typedef struct {
    uint8_t source_mac[MAC_ADDR_LEN];
    uint8_t destination_mac[MAC_ADDR_LEN];
    uint16_t vlan_id;
    uint8_t incoming_port;
} EthernetFrame;

/* Represents one entry in the switch's MAC address table. */
typedef struct {
    uint8_t mac_address[MAC_ADDR_LEN];
    uint8_t port;
    uint16_t vlan_id;
    uint8_t valid;
} MACEntry;

/* Compare two six-byte MAC addresses.
   Returns 1 if equal, otherwise 0. */
int compare_mac(const uint8_t mac1[MAC_ADDR_LEN],
                const uint8_t mac2[MAC_ADDR_LEN]) {
    for (int i = 0; i < MAC_ADDR_LEN; i++) {
        if (mac1[i] != mac2[i]) {
            return 0;
        }
    }

    return 1;
}

/* Print a MAC address in hexadecimal format. */
void print_mac_address(const uint8_t mac[MAC_ADDR_LEN]) {
    for (int i = 0; i < MAC_ADDR_LEN; i++) {
        printf("%02X", (unsigned)mac[i]);

        if (i < MAC_ADDR_LEN - 1) {
            printf(":");
        }
    }
}

/* Check whether a port belongs to the requested VLAN. */
int is_port_in_vlan(uint8_t port, uint16_t vlan_id) {
    if (port < 1 || port > MAX_PORTS) {
        return 0;
    }

    return port_vlan[port] == vlan_id;
}

/* Learn a source MAC address or update its existing port. */
int learn_mac(MACEntry table[],
              const uint8_t mac[MAC_ADDR_LEN],
              uint8_t port,
              uint16_t vlan_id) {
    int empty_index = -1;

    if (!is_port_in_vlan(port, vlan_id)) {
        printf("ERROR: Invalid port or VLAN membership.\n");
        return 0;
    }

    /* Search for an existing entry and remember an empty slot. */
    for (int i = 0; i < MAX_MAC_ENTRIES; i++) {
        if (table[i].valid == 1) {
            if (table[i].vlan_id == vlan_id &&
                compare_mac(table[i].mac_address, mac)) {

                /* Update the port if this MAC moved. */
                table[i].port = port;
                printf("Existing MAC entry updated.\n");
                return 1;
            }
        } else if (empty_index == -1) {
            empty_index = i;
        }
    }

    /* No empty slot is available. */
    if (empty_index == -1) {
        printf("MAC table is full. Learning failed.\n");
        return 0;
    }

    /* Store the new MAC address. */
    for (int i = 0; i < MAC_ADDR_LEN; i++) {
        table[empty_index].mac_address[i] = mac[i];
    }

    table[empty_index].port = port;
    table[empty_index].vlan_id = vlan_id;
    table[empty_index].valid = 1;

    printf("New MAC address learned.\n");
    return 1;
}

/* Search for a destination MAC in the specified VLAN.
   Returns the port number or -1 if not found. */
int lookup_mac(const MACEntry table[],
               const uint8_t mac[MAC_ADDR_LEN],
               uint16_t vlan_id) {
    for (int i = 0; i < MAX_MAC_ENTRIES; i++) {
        if (table[i].valid == 1 &&
            table[i].vlan_id == vlan_id &&
            compare_mac(table[i].mac_address, mac)) {

            return table[i].port;
        }
    }

    return -1;
}

/* Display all valid MAC table entries. */
void display_mac_table(const MACEntry table[]) {
    int count = 0;

    printf("\n========== MAC ADDRESS TABLE ==========\n");
    printf("%-20s %-10s %-10s\n", "MAC Address", "Port", "VLAN");

    for (int i = 0; i < MAX_MAC_ENTRIES; i++) {
        if (table[i].valid == 1) {
            print_mac_address(table[i].mac_address);

            printf("   %-10u %-10u\n",
                   (unsigned)table[i].port,
                   (unsigned)table[i].vlan_id);

            count++;
        }
    }

    if (count == 0) {
        printf("MAC table is empty.\n");
    }

    printf("Total entries: %d/%d\n",
           count, MAX_MAC_ENTRIES);
    printf("=======================================\n");
}

/* Clear the table by marking every entry as invalid. */
void clear_mac_table(MACEntry table[]) {
    for (int i = 0; i < MAX_MAC_ENTRIES; i++) {
        table[i].valid = 0;
    }

    printf("MAC address table cleared.\n");
}

/* Decide where an incoming frame should be forwarded. */
void forward_frame(const MACEntry table[],
                   const EthernetFrame *frame) {
    int destination_port;

    printf("\nForwarding decision:\n");

    destination_port = lookup_mac(
        table,
        frame->destination_mac,
        frame->vlan_id
    );

    /* Destination is already known. */
    if (destination_port != -1) {

        /* Do not send a frame back through its incoming port. */
        if (destination_port == frame->incoming_port) {
            printf("Destination is on the incoming port. "
                   "No forwarding required.\n");
            return;
        }

        if (!is_port_in_vlan((uint8_t)destination_port,
                             frame->vlan_id)) {
            printf("ERROR: Destination port is not in this VLAN.\n");
            return;
        }

        printf("Known destination: Unicast forwarding to Port %d.\n",
               destination_port);
        return;
    }

    /* Destination is unknown: flood within the same VLAN. */
    printf("Unknown destination: Flooding within VLAN %u.\n",
           (unsigned)frame->vlan_id);

    for (int port = 1; port <= MAX_PORTS; port++) {
        if (port == frame->incoming_port) {
            continue;
        }

        if (is_port_in_vlan((uint8_t)port, frame->vlan_id)) {
            printf("Sending frame to Port %d.\n", port);
        }
    }
}

/* Process one incoming frame from validation to forwarding. */
void process_frame(MACEntry table[],
                   const EthernetFrame *frame) {
    int learned;

    printf("\n========================================\n");
    printf("       PROCESSING INCOMING FRAME\n");
    printf("========================================\n");

    printf("Incoming Port: %u\n",
           (unsigned)frame->incoming_port);

    printf("VLAN ID: %u\n",
           (unsigned)frame->vlan_id);

    printf("Source MAC: ");
    print_mac_address(frame->source_mac);
    printf("\n");

    printf("Destination MAC: ");
    print_mac_address(frame->destination_mac);
    printf("\n");

    /* Validate the incoming port and its VLAN. */
    if (!is_port_in_vlan(frame->incoming_port,
                         frame->vlan_id)) {
        printf("ERROR: Frame rejected due to invalid "
               "port or VLAN membership.\n");
        return;
    }

    /* Learn the source MAC before looking up the destination. */
    learned = learn_mac(
        table,
        frame->source_mac,
        frame->incoming_port,
        frame->vlan_id
    );

    if (learned == 0) {
        printf("Warning: Source MAC learning was unsuccessful.\n");
        printf("Continuing with forwarding lookup.\n");
    }

    display_mac_table(table);

    /* Make the forwarding decision. */
    forward_frame(table, frame);
}

int main(void) {
    /* All entries initially have valid = 0. */
    MACEntry mac_table[MAX_MAC_ENTRIES] = {0};

    /* Frame 1: A sends to B. B is initially unknown. */
    EthernetFrame frame1 = {
        {0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0x01},
        {0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0x02},
        10,
        1
    };

    /* Frame 2: B replies to A. A is already known. */
    EthernetFrame frame2 = {
        {0xBB, 0xBB, 0xBB, 0xBB, 0xBB, 0x02},
        {0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0x01},
        10,
        2
    };

    /* Frame 3: A sends to an unknown destination C. */
    EthernetFrame frame3 = {
        {0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0x01},
        {0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0x03},
        10,
        1
    };

    /* Frame 4: Invalid VLAN for incoming Port 1. */
    EthernetFrame frame4 = {
        {0xDD, 0xDD, 0xDD, 0xDD, 0xDD, 0x04},
        {0xAA, 0xAA, 0xAA, 0xAA, 0xAA, 0x01},
        20,
        1
    };

    printf("VLAN-AWARE LAYER 2 SWITCH SIMULATOR\n");

    process_frame(mac_table, &frame1);
    process_frame(mac_table, &frame2);
    process_frame(mac_table, &frame3);
    process_frame(mac_table, &frame4);

    printf("\nFinal MAC address table:\n");
    display_mac_table(mac_table);

    /* Demonstrate the table reset function. */
    clear_mac_table(mac_table);
    display_mac_table(mac_table);

    return 0;
}
