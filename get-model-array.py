def build_array_string(array_name, array, is_float, var_type="s16"):
    if is_float:
        array_string = var_type + " " + array_name + "[" + str(len(array)) + "] = {"
    else:
        array_string = "s16 " + array_name + "[" + str(len(array)) + "] = {"
    for array_element in array:
        array_string += array_element
        if is_float:
            array_string += "F"
        array_string += ","
    array_string = array_string[:-1]
    array_string += "};"
    return array_string

file_name = input("file to parse: ")
model_name = input("name of model: ")
file = open(file_name, "r")
text = file.read()
file.close()

vertices = []
vertex_indices = []
normals = []
normal_indices = []
texture_coordinates = []
texture_coordinate_indices = []

lazy_vertices = []
lazy_int_vertices = []
lazy_tex = []
lazy_normals = []

lines = text.split("\n")

for line in lines:
    split_line = line.split(" ")
    if split_line[0] == "v":
        vertices.append(split_line[1])
        vertices.append(split_line[2])
        vertices.append(split_line[3])
    if split_line[0] == "vt":
        texture_coordinates.append(split_line[1])
        texture_coordinates.append(split_line[2])
    if split_line[0] == "vn":
        normals.append(split_line[1])
        normals.append(split_line[2])
        normals.append(split_line[3])
    if split_line[0] == "f":
        for face in split_line[1:]: # fix later when all face parameters are not specified
            split_face = face.split("/")
            #PROPER VERT START
            print(int(split_face[0]))
            lazy_int_vertices.append(100*float(vertices[(int(split_face[0])-1)*3]))
            lazy_int_vertices.append(100*float(vertices[(int(split_face[0])-1)*3+1]))
            lazy_int_vertices.append(100*float(vertices[(int(split_face[0])-1)*3+2]))

            lazy_vertices.append(float(vertices[(int(split_face[0])-1)*3]))
            lazy_vertices.append(float(vertices[(int(split_face[0])-1)*3+1]))
            lazy_vertices.append(float(vertices[(int(split_face[0])-1)*3+2]))
            #PROPER VERT END
            #lazy_int_vertices.append(100*float(vertices[int(split_face[0])]))
            #lazy_tex.append(vertices[int(split_face[1])])
            lazy_tex.append(texture_coordinates[(int(split_face[1])-1)*2])
            lazy_tex.append(texture_coordinates[(int(split_face[1])-1)*2+1])
            lazy_normals.append(vertices[int(split_face[2])])
            vertex_indices.append(split_face[0])
            texture_coordinate_indices.append(split_face[1])
            normal_indices.append(split_face[2])

print()
print(build_array_string(model_name + "_vertices", vertices, True), "\n")
print(build_array_string(model_name + "_vertex_indices", vertex_indices, False), "\n")
print(build_array_string(model_name + "_normals", normals, True), "\n")
print(build_array_string(model_name + "_normal_indices", normal_indices, False), "\n")
print(build_array_string(model_name + "_tex_coord", texture_coordinates, True), "\n")
print(build_array_string(model_name + "_tex_coord_indices", texture_coordinate_indices, False), "\n")
print("\nlazy method\n")
for i in range(len(lazy_int_vertices)):
    lazy_int_vertices[i] = str(int(lazy_int_vertices[i]))
print(build_array_string(model_name + "_vertices", lazy_int_vertices, False), "\n")
#print(build_array_string(model_name + "_texture_coords", lazy_tex, True, "f32"), "\n")
