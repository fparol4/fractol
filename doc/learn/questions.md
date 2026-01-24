[?] Why cast variables to assign
```c
if ((x >= 0 && x < WIDTH) && (y >= 0 && y < HEIGHT))
{
    pixel_addr = img->addr + (y * img->line_len + x * (img->bpp / 8));
    // why cast here?
    // the 'char' has only 1 byte of spacing
    // the 'unsigned int' has 4 bytes;
    // when writing directly on char the compiler
    // will write on the first byte only
    *(unsigned int*)pixel_addr = color;
}
```

[?] What are aspect ratios
```c
ci = (y - HEIGHT / 2.0) * (4.0 / HEIGHT);
cr = (x - WIDTH / 1.5) * (4.0 / WIDTH);
```

[?] What are the 'CR' and 'CI' and what are the other forms
of representing a complex using the X, Y
