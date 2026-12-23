CMP3005 Term Project - Practice set
===================================

This set has the same structure and size as the hidden test set you will
receive at the start of your presentation slot. The hidden set uses
different texts, so this set only lets you check that your program works,
how accurate it is, and how fast it is.

Contents
  accuracy/   main_doc.txt (60 sentences) + documents/ (200 documents,
              50 sentences each) + expected_output.txt
  speed/      the same 200 documents, main_doc.txt with 440 sentences
              + expected_output.txt
  answer_key.csv   all 40 copied sentences of accuracy/main_doc.txt: the
              source document, exact or edited, the edit made, and both
              versions of the sentence

What is in main_doc.txt
  40 sentences are copied from 8 documents: 28 copied exactly and 12 with
  small edits (a word added, removed or replaced, or two neighbouring words
  swapped). The other sentences appear in no document, so every other
  document has 0.0% similarity. The speed run contains the same 40 copied
  sentences plus 400 sentences that appear nowhere.

How to use it
  1. Copy main_doc.txt and documents/ from accuracy/ next to your program
     (or run your program in that folder), run the efficient version and
     compare your output with accuracy/expected_output.txt.
     The order of the sentence pairs inside a block does not matter.
  2. Do the same in speed/ with both your brute-force and your efficient
     version and compare their run times.
  3. If a sentence is missed, look it up in answer_key.csv to see which edit
     your matching rule did not handle.

At your presentation the hidden set is used in exactly the same way, so your
program must run on a folder you are given without any change to the code.

Texts: U.S. State of the Union addresses (1960-1999) and Herman Melville's
Moby-Dick, both in the public domain.
