gcc -Wall -Wextra -c linreg.c -o linreg.o  -lm -g -pg --sanitize=address
gcc -Wall -Wextra -c image_io.c -o image_io.o -lm -g -pg --sanitize=address
gcc -Wall -Wextra -c blocks.c -o blocks.o -lm -g -pg --sanitize=address
gcc -Wall -Wextra -c decompression.c -o decompression.o -lm -g -pg --sanitize=address
gcc -Wall -Wextra -c IFS.c -o IFS.o -lm -g -pg --sanitize=address
gcc -Wall -Wextra -c main.c -o main.o -lm -g -pg --sanitize=address

gcc -Wall -Wextra linreg.o image_io.o blocks.o decompression.o IFS.o main.o -o exe -lm -g -pg --sanitize=address
