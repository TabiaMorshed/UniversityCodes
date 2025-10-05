img = imread('bird.jpg');

density = 0.3; 
noisy_img = imnoise(img, 'salt & pepper', density);

[rows, cols] = size(noisy_img);
filtered_img = noisy_img; 

filter_size = 7;
pad = floor(filter_size / 2);

padded_img = padarray(noisy_img, [pad pad], 'replicate');

for i = 1:floor(rows/2)
    for j = 1:cols
        region = padded_img(i:i+2*pad, j:j+2*pad);
        sorted_values = sort(region(:));
        filtered_img(i, j) = sorted_values(ceil(numel(sorted_values) / 2)); 
    end
end

for i = floor(rows/2) + 1:rows
    for j = 1:cols
        
        region = padded_img(i:i+2*pad, j:j+2*pad);
       
        filtered_img(i, j) = min(region(:)); 
    end
end

figure;
subplot(1,2,1);
imshow(noisy_img);
title('Noise Applied Image');

subplot(1,2,2);
imshow(filtered_img);
title('Median (Top) and Min (Bottom) filter applied Image');

imwrite(filtered_img, 'A2_20200204027.jpg');
