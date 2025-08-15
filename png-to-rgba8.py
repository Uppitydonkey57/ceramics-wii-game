from PIL import Image
import numpy as np

def build_array_string(array_name, array, is_float):
    if is_float:
        array_string = "u32 " + array_name + "[" + str(len(array)) + "] = {"
    else:
        array_string = "u32 " + array_name + "[" + str(len(array)) + "] = {"
    for array_element in array:
        array_string += array_element
        if is_float:
            array_string += "F"
        array_string += ","
    array_string = array_string[:-1]
    array_string += "};"
    return array_string

image_name = input("name of file: ")
array_name = input("name of array: ")

image = Image.open(image_name)

rgba8_array = []

for y in range(image.height):
    for x in range(image.width):
        pixel = image.getpixel((x,y))
        print(pixel)
        color = 255
        if len(pixel) == 4:
            color = pixel[3]
        color = color << 8
        color |= pixel[2]
        color = color << 8
        color = pixel[1]
        color = color << 8
        color |= pixel[0]
        rgba8_array.append(str(color))

"""for y in range(image.height):
    for x in range(image.width):
        pixel = image.getpixel((x,y))
        print(pixel)
        color = 255
        if len(pixel) == 4:
            color = pixel[3]
        color = color << 8
        color |= pixel[2]
        color = color << 8
        color = pixel[1]
        color = color << 8
        color |= pixel[0]
        rgba8_array.append(str(color))"""

print(build_array_string(array_name, rgba8_array, False))

print("pixel width:", image.width)
print("pixel height:", image.height)
