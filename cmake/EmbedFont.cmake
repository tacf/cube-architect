file(READ "${INPUT}" bytes HEX)
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1," bytes "${bytes}")
# Wrap every eight bytes to keep generated lines short.
string(REPEAT "." 40 row)
string(REGEX REPLACE "(${row})" "\\1\n" bytes "${bytes}")
file(WRITE "${OUTPUT}" "static const unsigned char crumbline[] = {\n${bytes}\n};\n")
