// 00842654 FUN_00842654 size=71

void FUN_00842654(int param_1)

{
  int *piVar1;
  int iVar2;
  
  if (param_1 == *(int *)(*(int *)(param_1 + 0x1c) + 100)) {
    iVar2 = param_1;
  }
  else {
    iVar2 = *(int *)(param_1 + 0x14);
  }
  if (*(char *)(iVar2 + 0x10) == '\x01') {
    FUN_00842708(param_1,'\x01');
    return;
  }
  if (*(char *)(iVar2 + 0x10) == '\x02') {
    FUN_00842708(param_1,'\x02');
  }
  else {
    piVar1 = FUN_0080c3ac((int *)PTR_DAT_00807bec,'\x01',(undefined4 *)0x0);
    FUN_00804350((int)piVar1);
  }
  return;
}

