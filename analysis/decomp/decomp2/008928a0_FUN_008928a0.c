// 008928a0 FUN_008928a0 size=37

void FUN_008928a0(int *param_1)

{
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  
  FUN_00821edc((int)param_1);
  if (((char)param_1[0xc] != '\0') && ((*(byte *)(param_1 + 7) & 0x10) == 0)) {
    *(undefined1 *)(param_1 + 0xc) = 0;
    FUN_008926d8(param_1,CONCAT31((int3)((uint)extraout_EDX >> 8),1),extraout_ECX);
  }
  return;
}

