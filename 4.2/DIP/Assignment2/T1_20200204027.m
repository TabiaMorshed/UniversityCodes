I = imread('tree.png');
input = I;

I = double(I);

A = min(I(:));
B = max(I(:));
D = B - A;

M = 255;

if D < 10
    D = M - A;
end

R = (I - A) / D * M + A;

R = max(0, min(R, M));

R = uint8(R);

figure;
subplot(2, 2, 1);
imshow(input, []);
title('Input Image');

subplot(2, 2, 2);
imshow(R, []);
title('Output Image');

subplot(2, 2, 3);
input_hist = zeros(1, M+1);
for i = 1:numel(input)
    input_hist(input(i) + 1) = input_hist(input(i) + 1) + 1;
end
bar(0:M, input_hist, 1);
title('Histogram of Input Image');

subplot(2, 2, 4);
output_hist = zeros(1, M+1);
for i = 1:numel(R)
    output_hist(R(i) + 1) = output_hist(R(i) + 1) + 1;
end
bar(0:M, output_hist, 1);
title('Histogram of Output Image');

imwrite(R, 'T1_Output1_20200204027.png');
saveas(gcf, 'Input_Output_Histograms.png');
