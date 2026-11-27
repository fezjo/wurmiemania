// 00853ce4 FUN_00853ce4 size=22

undefined4 FUN_00853ce4(int param_1)

{
  undefined4 uVar1;
  
  uVar1 = 0xff000005;
  if (*(char *)(param_1 + 0x22f) == '\x02') {
    uVar1 = 0xff00000c;
  }
  return uVar1;
}

