clc; 
clear; 
close all;

sigma = input('Enter the sigma value: ');
if isempty(sigma) || sigma <= 0
    error('Invalid sigma value. Please enter a positive number.');
end

if exist('nature.jpg', 'file') ~= 2
    error('Error: Image file not found!');
end

S = rgb2gray(imread('nature.jpg'));
S = double(S); 


size_k = 13;
half_k = floor(size_k / 2);
[X, Y] = meshgrid(-half_k:half_k, -half_k:half_k);

gauss = exp(-(X.^2 + Y.^2) / (2 * sigma^2)) / (2 * pi * sigma^2);
gauss = gauss / sum(gauss(:));

[row, col] = size(S);
pad_size = half_k;
R = padarray(S, [pad_size, pad_size], 'both'); 
T = zeros(size(R)); 

for i = 1:row
   for j = 1:col
      N = R(i:i+2*pad_size, j:j+2*pad_size); 
      T(i+pad_size, j+pad_size) = sum(sum(N .* gauss)); 
   end
end

F = uint8(T(pad_size+1:end-pad_size, pad_size+1:end-pad_size));

figure; 
imshow(uint8(S)); 
title('Sample Input');

figure;
imshow(F, []);
title('Sample Output ');
