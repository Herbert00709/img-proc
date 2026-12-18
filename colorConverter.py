from PIL import Image
import numpy as np
import math

# sqrt( 0.299*R^2 + 0.587*G^2 + 0.114*B^2 )
# Rweight = 0.299
# Gweight = 0.587
# Bweight = 0.114
Rweight = 0.49
Gweight = 0.84
Bweight = 0.34

# Rlin = 0.2126
# Glin = 0.7152
# Blin = 0.0722

# Rlin = 0.2082
# Glin = 0.6814
# Blin = 0.0931

Rlin = 0.299
Glin = 0.587
Blin = 0.114

# Rlin = 0.2627
# Glin = 0.6780
# Blin = 0.0593

# powe = 1.9
# Rlin = 0.56**2.234
# Glin = 0.819**2.234
# Blin = 0.334**2.234

def amongus(color):
    ra,ga,ba = color
    ra=int(ra)
    ga=int(ga)
    ba=int(ba)
    x = (ra+ga+ba)/3
    A = [255, 0, 0]
    B = [0, 0, 255]
    sr,sg,sb=A
    er,eg,eb=B
    ratio = x / 256
    r = int(sr + (er - sr) * ratio)
    g = int(sg + (eg - sg) * ratio)
    b = int(sb + (eb - sb) * ratio)
    while(r + g + b < 255):
        if r < 255:
            r += 1
        elif g < 255:
            g += 1
        elif b < 255:
            b += 1
    while(r + g + b > 255):
        if r > 1:
            r -= 1
        elif g > 1:
            g -= 1
        elif b > 1:
            b -= 1
    
    return [r,g,b]

# Funkcja do zmiany kolorów pikseli (na razie tylko przykład - odwracanie kolorów)
def grayscale(pixel_array):
    new_pixel_array = pixel_array.copy()
    for i in range(len(pixel_array)):
        for j in range(len(pixel_array[0])):
            color = pixel_array[i][j]
            new_pixel_array[i][j] = math.sqrt((float(color[0])/256)**2*Rweight+(float(color[1])/256)**2*Gweight+(float(color[0])/256)**2*Bweight)*256
    return new_pixel_array

def fake_grayscale(pixel_array):
    new_pixel_array = pixel_array.copy()
    for i in range(len(pixel_array)):
        for j in range(len(pixel_array[0])):
            color = pixel_array[i][j]
            new_pixel_array[i][j] = int(color[0]*Rlin+color[1]*Glin+color[2]*Blin)
            # new_pixel_array[i][j] = color[0]*(Rlin**2.2)+color[1]*(Glin**2.2)+color[2]*(Blin**2.2)
            # new_pixel_array[i][j] = (color[0]**2)*Rlin*+(color[1]**2)*Glin+(color[2]**2)*Blin
            # new_pixel_array[i][j] = int(((((color[0]/255.0)**2)*Rlin+((color[1]/255.0)**2)*Glin+((color[2]/255.0)**2)*Blin)**0.5)*255.0)
            # new_pixel_array[i][j] = int(((((color[0]/255.0)**powe)*Rlin+((color[1]/255.0)**powe)*Glin+((color[2]/255.0)**powe)*Blin)**(1/powe))*255.0)
            # print(color, new_pixel_array[i][j])
    return new_pixel_array

def resaturate(pixel_array):
    # max brightness
    new_pixel_array = pixel_array.copy()
    for i in range(len(pixel_array)):
        for j in range(len(pixel_array[0])):
            color = pixel_array[i][j]

            # color= color * 7 // 8
            # color = color + 1

            if color[0]==0&color[1]==0&color[2]==0:
                color = color + 1
            grey = (color[0]*Rlin+color[1]*Glin+color[2]*Blin)
            # grey = ((((color[0]/255)**powe)*Rlin+((color[1]/255)**powe)*Glin+((color[2]/255)**powe)*Blin)**(1/powe))*255
            # grey = math.sqrt((float(color[0])/256)**2*Rlin+(float(color[1])/256)**2*Glin+(float(color[2])/256)**2*Blin)*256
            grey=max(grey,1)
            redCnst = 30
            color[0]=min(255,int(color[0]*redCnst/grey))
            color[1]=min(255,int(color[1]*redCnst/grey))    
            color[2]=min(255,int(color[2]*redCnst/grey))

            # temp = color
            # color=127*temp//grey
            
            new_pixel_array[i][j] = color
    return new_pixel_array


def funscale(pixel_array):
    new_pixel_array = pixel_array.copy()
    for i in range(len(pixel_array)):
        for j in range(len(pixel_array[0])):
            color = pixel_array[i][j]
            new_pixel_array[i][j] = amongus(color)
    return new_pixel_array

# Wczytywanie obrazu
def load_image(image_path):
    image = Image.open(image_path)
    # Konwertowanie obrazu do tablicy numpy
    pixel_array = np.array(image)
    return pixel_array

# Zapisywanie obrazu
def save_image(pixel_array, output_path):
    # Konwertowanie tablicy numpy z powrotem do obrazu
    new_image = Image.fromarray(pixel_array)
    new_image.save(output_path)

# Główna funkcja
def main():
    print(Rlin+Glin+Blin)
    input_image_path = 'palette.jpg'  # Zamień na ścieżkę do swojego obrazu
    output_image_path = 'output_image.jpg'      # Zamień na żądaną ścieżkę wyjściową

    # Wczytywanie obrazu
    pixel_array = load_image(input_image_path)
    grpa = fake_grayscale(pixel_array)

    # Zmiana kolorów pikseli
    # fun_scale_img = funscale(pixel_array)
    # save_image(fun_scale_img, "1.jpg")

    img = Image.open('1.jpg').convert('L')
    img.save('truegreyscale.png')
    img = Image.open('1.jpg').convert('L')
    img.save('truegreyscale.png')

    resatur_img = resaturate(pixel_array)
    save_image(resatur_img, "resaturated2.jpg")
    save_image(grpa, "orig_gray.jpg")
    pixel_array = resatur_img

    gray_scale_img = grayscale(pixel_array)
    save_image(gray_scale_img, "mygrayscale.jpg")
    fake_gray = fake_grayscale(pixel_array)
    save_image(fake_gray, "fakeGray.jpg")


if __name__ == '__main__':
    main()