% Loading three images
image1 = imread('1.jpg');
image2 = imread('2.jpg');
image3 = imread('3.jpg');

% Checking if images have the same resolution, resizing if necessary
[rows, cols, ~] = size(image1);
image2 = imresize(image2, [rows, cols]);
image3 = imresize(image3, [rows, cols]);

% Spliting each image vertically into two equal parts
midCol = floor(cols / 2);

part1 = image1(:, 1:midCol, :); 
part3 = image2(:, 1:midCol, :); 
part5 = image3(:, 1:midCol, :); 

% Creating output parts with specific color channels
output_part1 = zeros(size(part1), 'uint8'); % Initializing as black
output_part1(:, :, 1) = part1(:, :, 1);    % Keeping only red channel

output_part3 = zeros(size(part3), 'uint8'); 
output_part3(:, :, 2) = part3(:, :, 2);    % green

output_part5 = zeros(size(part5), 'uint8'); 
output_part5(:, :, 3) = part5(:, :, 3);    % blue

% Combining the parts horizontally to form the output image
output_image = [output_part1, output_part3, output_part5];

% Display the images
figure;
subplot(2, 2, 1), imshow(image1), title('Image 1');
subplot(2, 2, 2), imshow(image2), title('Image 2');
subplot(2, 2, 3), imshow(image3), title('Image 3');
subplot(2, 2, 4), imshow(output_image), title('Output Image');

% Saving the output image
imwrite(output_image, '20200204027.jpg');
