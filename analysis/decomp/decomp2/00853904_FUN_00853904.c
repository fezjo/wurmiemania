// 00853904 FUN_00853904 size=126

void FUN_00853904(int *param_1,undefined4 param_2,undefined4 param_3)

{
  char cVar1;
  int iVar2;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  char cVar3;
  
  cVar3 = (char)param_2;
  if (cVar3 != *(char *)((int)param_1 + 0x22f)) {
    if ((cVar3 == '\x01') && ((char)param_1[0x8c] == '\0')) {
      FUN_00853c68((int)param_1,'\x01');
      param_3 = extraout_ECX;
      param_2 = extraout_EDX;
    }
    if ((*(byte *)(param_1 + 7) & 0x10) == 0) {
      FUN_0083dde0(param_1);
      param_3 = extraout_ECX_00;
      param_2 = extraout_EDX_00;
    }
    cVar1 = *(char *)((int)param_1 + 0x22f);
    *(char *)((int)param_1 + 0x22f) = cVar3;
    if (((cVar3 == '\x02') || (cVar1 == '\x02')) && (*(char *)((int)param_1 + 0x1a5) == '\0')) {
      iVar2 = FUN_00853ce4((int)param_1);
      FUN_0083a24c((int)param_1,iVar2);
      param_3 = extraout_ECX_01;
      param_2 = extraout_EDX_01;
    }
    if ((*(byte *)(param_1 + 7) & 0x10) == 0) {
      FUN_0083df7c(param_1);
      param_3 = extraout_ECX_02;
      param_2 = extraout_EDX_02;
    }
    if (cVar3 == '\x01') {
      FUN_00852c88(param_1,CONCAT31((int3)((uint)param_2 >> 8),1),param_3);
    }
  }
  return;
}

