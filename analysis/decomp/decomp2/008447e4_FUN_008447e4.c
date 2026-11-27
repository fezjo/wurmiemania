// 008447e4 FUN_008447e4 size=80

int FUN_008447e4(int param_1,int param_2)

{
  int iVar1;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 uVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 uVar3;
  int local_c;
  undefined1 local_8 [4];
  
  if (*(int *)(param_2 + 0xc) == 0) {
    local_c = FUN_00842ad0(param_2);
    iVar1 = FUN_00842654(param_2);
    local_c = local_c + iVar1;
    uVar2 = extraout_ECX_00;
    uVar3 = extraout_EDX_00;
  }
  else {
    local_c = FUN_00842ad0(*(int *)(param_2 + 0xc));
    uVar2 = extraout_ECX;
    uVar3 = extraout_EDX;
  }
  FUN_00844754(*(int *)(*(int *)(param_1 + 100) + 8),uVar3,uVar2,(int)(local_8 + 4));
  return local_c;
}

