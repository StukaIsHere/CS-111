# A Kernel Seedling
The following are notes for Lab 0 in CS 111, taught by Professor Harry Xu in Winter 2026. The code and documentation was written by Isaac Lee.

## Building
```shell
make
```

## Running
```shell
sudo insmod proc_count.ko
cat /proc/count
```
After running the on my VM, /proc/count only had the integer "81" written in it.

## Cleaning Up
```shell
make clean
```

## Testing
```python
sudo rmmod proc_count
python -m unittest
```
The "sudo rmmod" command is only needed if you have already ran the file and need to run the unit tests.
The result of running the unit tests in Python was:
```shell
Ran 3 tests in 9.188s

OK
```

Report which kernel release version you tested your module on
(hint: use `uname`, check for options with `man uname`).
It should match release numbers as seen on https://www.kernel.org/.

```shell
uname -r -s -v
```
The kernel release version I tested my module on is "5.14.8-arch-1".