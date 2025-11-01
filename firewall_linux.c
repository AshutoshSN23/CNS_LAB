#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("--- Configuring Linux Firewall (iptables) ---\n");
    
    // 1. Add rule to BLOCK a specific IP
    printf("Adding rule to block 192.168.1.100...\n");
    system("sudo iptables -A INPUT -s 192.168.1.100 -j DROP");

    // 2. Add rule to ALLOW a specific port
    printf("\nAdding rule to allow TCP port 22 (SSH)...\n");
    system("sudo iptables -A INPUT -p tcp --dport 22 -j ACCEPT");

    printf("\n--- Rules have been added. ---");
    printf("\nTo see all rules, run: sudo iptables -L -n\n");
    printf("To remove the rules, run:\n");
    printf("sudo iptables -D INPUT -s 192.168.1.100 -j DROP\n");
    printf("sudo iptables -D INPUT -p tcp --dport 22 -j ACCEPT\n");

    return 0;
}
