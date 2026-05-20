# Linux Commands Answer Sheet
# Covers all sets from the lab document

# ============================================================
# SET 1 - Using ls as source
# ============================================================

# 1. Redirect ls output to outfile, use as input for rest
ls > outfile

# 2. Select lines with digits, redirect to 'list'
grep '[0-9]' outfile > list

# 3. Assign execute to owner, remove read from others (relative)
chmod u+x,o-r test

# 4. Create alias 'rm' that always deletes interactively
alias rm='rm -i'

# 5. Count currently logged-in users
who | wc -l


# ============================================================
# SET 2 - Using cat as source
# ============================================================

# 1. Redirect cat output to outfile
cat somefile > outfile

# 2. List all hidden files in current directory, store in 'hidden'
ls -a | grep '^\.' > hidden

# 3. Assign write to owner, remove execute from others (absolute)
#    Original permissions assumed: rw-r--r-- = 644
#    Add write to owner = keep, remove execute from other = already gone
#    Target: owner=rw(6), group=r(4), other=r(4) -> already 644
#    If owner had no write: chmod 644 test
chmod 644 test

# 4. Create soft and hard link for a file
ln -s test test_softlink      # soft link
ln test test_hardlink         # hard link

# 5. Convert lowercase to uppercase
tr 'a-z' 'A-Z' < test > uppercase_output

# 6. Extract 1st and 10th character of each line
cut -c1,10 test

# 7. Display how many times lines are repeated
sort test | uniq -c


# ============================================================
# SET 3 - Using cp as source
# ============================================================

# 1. Redirect cp command output to outfile
cp sourcefile destfile > outfile 2>&1

# 2. Select lines with 4-letter words, redirect to 'list'
grep -o '\b[a-zA-Z]\{4\}\b' outfile > list

# 3. Assign write to owner, remove read from group (relative)
chmod u+w,g-r test

# 4. Create alias 'ls' that always shows hidden files
alias ls='ls -a'

# 5. Count number of words in 'list' file
wc -w list


# ============================================================
# SET 4 - Using mv as source
# ============================================================

# 1. Redirect mv output to outfile
mv file1 file2 > outfile 2>&1

# 2. List hidden files, store in 'hidden'
ls -a | grep '^\.' > hidden

# 3. Assign write to group, remove execute from owner (absolute)
#    owner=rw(6), group=rw(6), other=r(4) -> 664, then remove execute from owner -> same
chmod 664 test

# 4. Create soft and hard link
ln -s test test_softlink
ln test test_hardlink

# 5. Convert lowercase to uppercase
tr 'a-z' 'A-Z' < test > uppercase_output

# 6. Extract 2nd and 3rd character of each line
cut -c2,3 test

# 7. Display how many times lines are repeated
sort test | uniq -c


# ============================================================
# SET 5 - Using grep as source
# ============================================================

# 1. Redirect grep output to outfile
grep "pattern" somefile > outfile

# 2. Select lines with digits, redirect to 'list'
grep '[0-9]' outfile > list

# 3. Assign execute to other, remove write from group (relative)
chmod o+x,g-w test

# 4. Create alias 'rm' for interactive delete
alias rm='rm -i'

# 5. Count currently logged-in users
who | wc -l


# ============================================================
# SET 6 - Using head as source
# ============================================================

# 1. Redirect head output to outfile
head -20 somefile > outfile

# 2. List hidden files, store in 'hidden'
ls -a | grep '^\.' > hidden

# 3. Assign write to owner, remove execute from other (absolute)
chmod 644 test

# 4. Create soft and hard link
ln -s test test_softlink
ln test test_hardlink

# 5. Convert lowercase to uppercase
tr 'a-z' 'A-Z' < test > uppercase_output

# 6. Extract 1st and 10th character of each line
cut -c1,10 test

# 7. Display how many times lines are repeated
sort test | uniq -c
