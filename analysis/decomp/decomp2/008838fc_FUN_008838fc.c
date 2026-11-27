// 008838fc FUN_008838fc size=46

void FUN_008838fc(int param_1,undefined4 param_2,undefined4 param_3)

{
  byte bVar1;
  int iVar2;
  
  if ((*(byte *)(param_1 + 0x1c) & 1) == 0) {
    iVar2 = CONCAT31((int3)((uint)param_2 >> 8),*(undefined1 *)(param_1 + 0x60)) + -1;
    bVar1 = (byte)iVar2;
    if ((((bVar1 < 2) && ((*(byte *)(param_1 + 0x1c) & 0x10) == 0)) &&
        (*(int *)(param_1 + 0x34) != 0)) && (*(char *)(param_1 + 0x58) != '\0')) {
      FUN_00883398(param_1,CONCAT31((int3)((uint)iVar2 >> 8),bVar1 - 2),param_3);
    }
    else {
      FUN_00883414(param_1);
    }
  }
  return;
}

