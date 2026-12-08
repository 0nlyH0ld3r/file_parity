# About the program

Click here if all you with is to know [**how to use**](#how-to-use) the program.

I had this idea some day at college after learning the concept of [**parity**](#parity) on
my Computer's Architecture class (IFBA - Campus Salvador), thus began searching
and planning how should I make this "proof of concept for my self" program.

This program is, probably, useless. Still, I wanted to make it work because I
found the idea to be really interesting (Also, it was nice and fun idea for making
a CLI. Just doing stuff I wasnt really interested for the sake of doing a CLI was
actually a pain, so I'm glad I got something that really fired me up) and, both coding
and searching, may help me learn better these RAID concepts.

# Parity

Parity is a concept I learnt at my Computer's Architecture classes from college
(IFBA - Campus Salvador). The teacher taught us about the RAID technics and thus
we got to know about the parity concept (introduced by RAID 3 and improved by
RAID 4, 5 and 6).

It consists on saving a "backup" of multiple disk's data on a separate disk
(or a separate block inside of each disk, such as RAID 5 and 6) by saving
a calculated result from all of them. That way, if we lose 1 (or 2 for RAID 6),
we are able to rebuild the lost disk(s).

There're some methods for calculating the parity (Specially for RAID 6, which,
unlikely the other ones, has 2 parities instead of a single one).

## Parity methods

The only method i actually really know is the Simple XOR one (The one mainly used
on RAID 3, 4 e 5).

RAID 6 has a more complex design since it has 2 parities for each block distributed
between the disks (each disk has 2 parity block inside of them. At least that's how
it is for 6 disks, which is the bare minimum for it). Because of that it requires
a more complex way of calculating its parities, such as:

-

### Simple XOR

The method I used for this program was doing a simple XOR between each byte (char)
from each file and storing the result.

The theory is relatively simple.


- 1:

$0 \oplus A = A$

- 2:

$A \oplus B = C$

- 3:

$C \oplus B = A$

$C \oplus A = B$

--------------------------

1. For every A, 0 XOR A will be equal to A

2. **$A \oplus B = C$**

3. Substituting one of the operrands by the result of their XOR will always result
in the substituted operand.

--------------------------

That being told, now we know two things:

So we get **parity** by doing:

**$file1 \oplus file2 \oplus file3 \oplus fileN$**


And, if we substitute any of the previous files by the calculated parity, we should be
able to rebuild it. That is, only if all the previous files used to calculate
the parity are operrands on that operation, except by the one we are trying to rebuild.

# How to use
