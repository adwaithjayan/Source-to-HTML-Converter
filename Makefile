CC = gcc
SRC = main.c file_handler.c converter.c html_writer.c token_extractor.c token_classifier.c

source_to_html: $(SRC) main.h
	$(CC) $(SRC) -o source_to_html

clean:
	rm -f source_to_html

.PHONY: clean