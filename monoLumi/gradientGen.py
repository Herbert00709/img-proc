from PIL import Image, ImageDraw, ImageFont
import numpy as np

def create_gradient_with_numbers(width=800, height=400, num_labels=10):
    """
    Create a gradient image with numerical indicators above the gradient.

    Parameters:
    width (int): Width of the image.
    height (int): Height of the image.
    num_labels (int): Number of numerical labels to display above the gradient.

    Returns:
    None
    """
    # Create an empty image with RGB mode
    img = Image.new("RGB", (width, height), color=(0,255,255))
    draw = ImageDraw.Draw(img)

    # Generate the gradient (left to right)
    gradient = np.linspace(0, 255, width, dtype=np.uint8)  # Horizontal gradient
    cool_gradient_array = np.zeros((height, width, 3), dtype=np.uint8)
    cool_gradient_array[:, :, 0] = gradient  # Set red channel
    cool_gradient_array[:, :, 1] = gradient         # Green channel = 0
    cool_gradient_array[:, :, 2] = gradient         # Blue channel = 0

    # Create an image from the gradient array
    gradient_image = Image.fromarray(cool_gradient_array, mode="RGB")

    # Paste the gradient onto the image
    # img.paste(gradient_image, (0, int(height / 4)))
    img.paste(gradient_image, (0, -int(height/2)))

    # Add numerical labels above the gradient
    font_size = 20
    try:
        font = ImageFont.truetype("arial.ttf", font_size)  # Use a system font
    except IOError:
        font = ImageFont.load_default()  # Fallback if the font is not available

    step = width // num_labels
    for i in range(num_labels + 1):
        x = i * step
        value = int((i / num_labels) * 1000)
        label = str(value)
        text_width = draw.textlength(label, font=font)
        text_height = 16
        if(value<400):
            draw.text((x - text_width // 2, int(height*3 / 8) - text_height // 2), label, fill="white", font=font)
        else:
            draw.text((x - text_width // 2, int(height*3 / 8) - text_height // 2), label, fill="black", font=font)

    # Save or show the image
    img.show()
    img.save("gradient_with_numbers.png")

if __name__ == "__main__":
    create_gradient_with_numbers()
