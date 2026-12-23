#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

static const char *COLORS[] = {
    "black", "brown", "red", "orange", "yellow",
    "green", "blue", "violet", "grey", "white"
};

static void to_lower(char *s) {
    for (; *s; ++s) *s = (char)tolower((unsigned char)*s);
}

static int color_digit(const char *name) {
    for (int i = 0; i < 10; ++i) {
        if (strcmp(name, COLORS[i]) == 0) return i;
    }
    return -1;
}

static double tolerance_value(const char *name) {
    if (strcmp(name, "brown") == 0) return 1.0;
    if (strcmp(name, "red") == 0) return 2.0;
    if (strcmp(name, "gold") == 0) return 5.0;
    if (strcmp(name, "silver") == 0) return 10.0;
    return 20.0;
}

static void format_ohms(double ohms) {
    if (ohms >= 1e6) printf("%.2f MOhm", ohms / 1e6);
    else if (ohms >= 1e3) printf("%.2f kOhm", ohms / 1e3);
    else printf("%.2f Ohm", ohms);
}

int main(void) {
    int choice;
    printf("1. Decode 4-band resistor\n2. Series & parallel (2 resistors)\n3. Ohm's Law (find V = I * R)\nChoice: ");
    if (scanf("%d", &choice) != 1) return 1;

    if (choice == 1) {
        char b1[16], b2[16], b3[16], b4[16];
        printf("Enter 4 band colors (e.g. yellow violet red gold): ");
        if (scanf("%15s %15s %15s %15s", b1, b2, b3, b4) != 4) return 1;
        to_lower(b1); to_lower(b2); to_lower(b3); to_lower(b4);

        int d1 = color_digit(b1), d2 = color_digit(b2), mult = color_digit(b3);
        if (d1 < 0 || d2 < 0 || mult < 0) {
            printf("Invalid color band name.\n");
            return 1;
        }
        double ohms = (d1 * 10 + d2) * pow(10.0, mult);
        printf("Value: ");
        format_ohms(ohms);
        printf(" (+/- %.0f%%)\n", tolerance_value(b4));
    } else if (choice == 2) {
        double r1, r2;
        printf("Enter R1 and R2 in Ohms: ");
        if (scanf("%lf %lf", &r1, &r2) != 2 || r1 <= 0 || r2 <= 0) return 1;
        printf("Series:   "); format_ohms(r1 + r2); printf("\n");
        printf("Parallel: "); format_ohms((r1 * r2) / (r1 + r2)); printf("\n");
    } else if (choice == 3) {
        double current, resistance;
        printf("Enter current (A) and resistance (Ohm): ");
        if (scanf("%lf %lf", &current, &resistance) != 2) return 1;
        printf("Voltage: %.3f V\n", current * resistance);
    }
    return 0;
}

