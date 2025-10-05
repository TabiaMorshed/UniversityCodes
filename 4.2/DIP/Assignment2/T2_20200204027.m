image = imread('bird.png');

if size(image, 3) == 3
    grayscale_image = rgb2gray(image);
else
    grayscale_image = image;
end

[rows, cols] = size(grayscale_image);

lsb_bit_plane = zeros(rows, cols);
second_bit_plane = zeros(rows, cols);
seventh_bit_plane = zeros(rows, cols);
msb_bit_plane = zeros(rows, cols);

for row = 1:rows
    for col = 1:cols
        pixel_value = grayscale_image(row, col);
        
        lsb_bit_plane(row, col) = mod(floor(pixel_value / 2^0), 2);
        second_bit_plane(row, col) = mod(floor(pixel_value / 2^1), 2);
        seventh_bit_plane(row, col) = mod(floor(pixel_value / 2^6), 2);
        msb_bit_plane(row, col) = mod(floor(pixel_value / 2^7), 2);
    end
end

lsb_bit_plane = uint8(lsb_bit_plane * 255);
second_bit_plane = uint8(second_bit_plane * 255);
seventh_bit_plane = uint8(seventh_bit_plane * 255);
msb_bit_plane = uint8(msb_bit_plane * 255);

figure;

subplot(3, 2, 1);
imshow(grayscale_image);
title('Original Image');

subplot(3, 2, 2);
imshow(lsb_bit_plane);
title('1st Bit Plane (LSB)');

subplot(3, 2, 3);
imshow(second_bit_plane);
title('2nd Bit Plane');

subplot(3, 2, 4);
imshow(seventh_bit_plane);
title('7th Bit Plane');

subplot(3, 2, 5);
imshow(msb_bit_plane);
title('8th Bit Plane (MSB)');

imwrite(lsb_bit_plane, 'T2_Output1_20200204027.png');
imwrite(second_bit_plane, 'T2_Output2_20200204027.png');
imwrite(seventh_bit_plane, 'T2_Output3_20200204027.png');
imwrite(msb_bit_plane, 'T2_Output4_20200204027.png');
