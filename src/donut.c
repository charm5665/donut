#include <math.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 22
#define BUFFER_SIZE (WIDTH * HEIGHT)

int main(void) {
    float A = 0.0f;
    float B = 0.0f;
    char output[BUFFER_SIZE];
    float zbuffer[BUFFER_SIZE];
    const char *luminance = ".,-~:;=!*#$@";

    printf("\x1b[2J");

    for (;;) {
        memset(output, ' ', BUFFER_SIZE);
        memset(zbuffer, 0, sizeof(zbuffer));

        float cosA = cosf(A), sinA = sinf(A);
        float cosB = cosf(B), sinB = sinf(B);

        for (float theta = 0.0f; theta < 6.2831853f; theta += 0.07f) {
            float costheta = cosf(theta);
            float sintheta = sinf(theta);

            for (float phi = 0.0f; phi < 6.2831853f; phi += 0.02f) {
                float cosphi = cosf(phi);
                float sinphi = sinf(phi);

                float circleX = 2.0f + costheta;
                float circleY = sintheta;

                float x = circleX * (cosB * cosphi + sinA * sinB * sinphi) - circleY * cosA * sinB;
                float y = circleX * (sinB * cosphi - sinA * cosB * sinphi) + circleY * cosA * cosB;
                float z = 5.0f + cosA * circleX * sinphi + circleY * sinA;
                float ooz = 1.0f / z;

                int xp = (int)(WIDTH / 2.0f + 30.0f * ooz * x);
                int yp = (int)(HEIGHT / 2.0f - 15.0f * ooz * y);

                float L = cosphi * costheta * sinB
                        - cosA * costheta * sinphi
                        - sinA * sintheta
                        + cosB * (cosA * sintheta - costheta * sinA * sinphi);

                if (xp >= 0 && xp < WIDTH && yp >= 0 && yp < HEIGHT) {
                    int idx = xp + WIDTH * yp;
                    if (ooz > zbuffer[idx]) {
                        zbuffer[idx] = ooz;
                        int lum_idx = (int)(L * 8.0f);
                        if (lum_idx < 0) lum_idx = 0;
                        if (lum_idx > 11) lum_idx = 11;
                        output[idx] = luminance[lum_idx];
                    }
                }
            }
        }

        printf("\x1b[H");
        for (int row = 0; row < HEIGHT; row++) {
            fwrite(&output[row * WIDTH], 1, WIDTH, stdout);
            putchar('\n');
        }
        fflush(stdout);

        A += 0.04f;
        B += 0.02f;
        usleep(30000);
    }

    return 0;
}
