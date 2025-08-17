file_path = input(".c filepath:")

output = ""

with open(file_path, 'r') as file:
    for line in file:
        if line.startswith("const"):
            if "[]" in line:
                for string in line.split(" "):
                    if string.endswith("[]"):
                        map_name = string[:-2]
            else:
                image_name = line.split(" ")[-3]
                line += "    .header = {\n"
                
        if line.startswith("  .header"):
            line = "        "+line[9:]
        if line.startswith("        .cf"):
            cf = line
            continue
        if line.startswith("        .magic"):
            line = line + cf + "        .flags = 0,\n"

        if line.startswith("  .data"):
            line = "  "+line

        if line.startswith("    .data_size"):
            line = "        .reserved_2 = 0\n    },\n"+line

        output += line

with open("output/"+file_path[:-2]+".h","w") as file:
    file.writelines(output[:-3]+"    .reserved = NULL\n};")

print(output)