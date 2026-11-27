// 00831cfc FUN_00831cfc size=101

void FUN_00831cfc(int param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,char param_5,
                 undefined1 *param_6)

{
  char cVar1;
  int iVar2;
  
  if ((param_5 == '\0') || (param_6 == (undefined1 *)0x0)) {
    cVar1 = '\x01';
  }
  else {
    FUN_00831bbc(param_1,CONCAT31((int3)((uint)param_2 >> 8),*param_6));
    iVar2 = (**(code **)PTR_DAT_008c3c58)();
    cVar1 = '\x01' - (iVar2 == 0);
  }
  if (cVar1 != '\0') {
    (**(code **)PTR_DAT_008c3e7c)();
  }
  return;
}

