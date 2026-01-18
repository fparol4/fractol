#include <mlx.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>

#define WIDTH 1280
#define HEIGHT 720
#define MAX_ITER 500
#define THREAD_COUNT 16 // Adjust to your CPU cores

typedef struct s_vars {
    void    *mlx;
    void    *win;
    void    *img;
    char    *addr;
    int     bpp;
    int     line_len;
    int     endian;
    double  x_min;
    double  x_max;
    double  y_min;
    double  y_max;
    int     palette[MAX_ITER + 1];
} t_vars;

typedef struct s_thread {
    int     y_start;
    int     y_end;
    t_vars  *v;
} t_thread;

// Pre-calculated sine-wave palette
void init_palette(t_vars *v) {
    for (int i = 0; i < MAX_ITER; i++) {
        double t = (double)i / 30.0;
        int r = (int)(sin(0.3 * t) * 127 + 128);
        int g = (int)(sin(0.3 * t + 2) * 127 + 128);
        int b = (int)(sin(0.3 * t + 4) * 127 + 128);
        v->palette[i] = (r << 16 | g << 8 | b);
    }
    v->palette[MAX_ITER] = 0x000000;
}

// Check if point is in Main Cardioid or Period-2 Bulb
int is_in_set(double x, double y) {
    double y2 = y * y;
    double q = (x - 0.25) * (x - 0.25) + y2;
    if (q * (q + (x - 0.25)) < 0.25 * y2) return 1;
    if ((x + 1.0) * (x + 1.0) + y2 < 0.0625) return 1;
    return 0;
}

void *render_slice(void *arg) {
    t_thread *t = (t_thread *)arg;
    t_vars *v = t->v;
    double dx = (v->x_max - v->x_min) / WIDTH;
    double dy = (v->y_max - v->y_min) / HEIGHT;

    for (int py = t->y_start; py < t->y_end; py++) {
        double c_im = v->y_min + py * dy;
        for (int px = 0; px < WIDTH; px++) {
            double c_re = v->x_min + px * dx;
            int iter = 0;

            if (is_in_set(c_re, c_im)) iter = MAX_ITER;
            else {
                double x = 0, y = 0, x2 = 0, y2 = 0;
                while (x2 + y2 <= 4.0 && iter < MAX_ITER) {
                    y = (x + x) * y + c_im;
                    x = x2 - y2 + c_re;
                    x2 = x * x;
                    y2 = y * y;
                    iter++;
                }
            }
            *(unsigned int *)(v->addr + (py * v->line_len + px * (v->bpp / 8))) = v->palette[iter];
        }
    }
    return (NULL);
}

void render(t_vars *v) {
    pthread_t threads[THREAD_COUNT];
    t_thread data[THREAD_COUNT];
    int slice = HEIGHT / THREAD_COUNT;

    for (int i = 0; i < THREAD_COUNT; i++) {
        data[i].y_start = i * slice;
        data[i].y_end = (i == THREAD_COUNT - 1) ? HEIGHT : (i + 1) * slice;
        data[i].v = v;
        pthread_create(&threads[i], NULL, render_slice, &data[i]);
    }
    for (int i = 0; i < THREAD_COUNT; i++) pthread_join(threads[i], NULL);
    mlx_put_image_to_window(v->mlx, v->win, v->img, 0, 0);
}

int mouse_hook(int button, int x, int y, t_vars *v) {
    double m_re = v->x_min + x * (v->x_max - v->x_min) / WIDTH;
    double m_im = v->y_min + y * (v->y_max - v->y_min) / HEIGHT;
    double zoom = (button == 4) ? 0.5 : (button == 5) ? 1.5 : 1.0;
    if (zoom != 1.0) {
        v->x_min = m_re + (v->x_min - m_re) * zoom;
        v->x_max = m_re + (v->x_max - m_re) * zoom;
        v->y_min = m_im + (v->y_min - m_im) * zoom;
        v->y_max = m_im + (v->y_max - m_im) * zoom;
        render(v);
    }
    return (0);
}

int main(void) {
    t_vars v = {0};
    v.x_min = -2.0; v.x_max = 1.0; v.y_min = -1.2; v.y_max = 1.2;
    v.mlx = mlx_init();
    v.win = mlx_new_window(v.mlx, WIDTH, HEIGHT, "Mandelbrot Ultra Opt");
    v.img = mlx_new_image(v.mlx, WIDTH, HEIGHT);
    v.addr = mlx_get_data_addr(v.img, &v.bpp, &v.line_len, &v.endian);
    init_palette(&v);
    render(&v);
    mlx_mouse_hook(v.win, mouse_hook, &v);
    mlx_loop(v.mlx);
    return (0);
}
