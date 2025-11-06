/* Portable main for running Tiny Transformers without PULP SDK */

#include "portable_compat.h"
#include "portable_net.h"

int main(int argc, char** argv) {
    printf("================================================\n");
    printf("   Tiny Transformers - Portable C Version\n");
    printf("================================================\n");
    printf("\n");
    printf("Model: stories260K (260K parameters)\n");
    printf("Prompt: \"%s\"\n", PROMPT);
    printf("Max tokens: %d\n", STEPS);
    printf("Temperature: %.2f\n", TEMPERATURE);
    printf("\n");
    printf("Generating story...\n");
    printf("------------------------------------------------\n");
    
    /* Run the transformer */
    net_step();
    
    printf("\n");
    printf("================================================\n");
    printf("Story generation complete!\n");
    printf("================================================\n");
    
    return 0;
}
