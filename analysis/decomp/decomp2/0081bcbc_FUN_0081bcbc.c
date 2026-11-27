// 0081bcbc FUN_0081bcbc size=99

void FUN_0081bcbc(int *param_1,undefined *param_2,undefined4 *param_3)

{
  byte *pbVar1;
  int iVar2;
  undefined4 uVar3;
  undefined1 local_5c;
  undefined2 local_5b;
  char local_59;
  undefined2 uStack_58;
  undefined4 auStack_56 [18];
  
  local_5c = 0xff;
  local_5b = 10;
  pbVar1 = (byte *)FUN_008093a4(&local_59,param_2,0x3f);
  pbVar1 = FUN_008094d4(pbVar1);
  iVar2 = FUN_008092e8((char *)pbVar1);
  *(undefined2 *)((int)auStack_56 + iVar2 + -2) = 0x1030;
  *(undefined4 *)((int)auStack_56 + iVar2) = 0;
  FUN_0081bab0(param_1,&local_5c,iVar2 + 10);
  uVar3 = FUN_0081b84c(param_1);
  *param_3 = uVar3;
  return;
}

