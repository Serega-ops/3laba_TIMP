.PHONY: all docs pdf clean_docs

all: docs pdf

docs:
	doxygen Doxyfile

pdf: docs
	cd latex && make

clean_docs:
	rm -rf html latex
