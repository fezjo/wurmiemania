// 0084cf28 FUN_0084cf28 size=109

undefined4 FUN_0084cf28(int *param_1,int param_2,char param_3)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if (((param_3 == '\0') &&
      (uVar1 = FUN_00803d10(param_1,(int)PTR_PTR_00848d00), (char)uVar1 != '\0')) &&
     (iVar2 = (**(code **)(*param_1 + 0x34))(), param_2 == iVar2)) {
    uVar3 = FUN_0084e24c((int)param_1);
  }
  else {
    for (iVar2 = FUN_0084cef8((int)param_1); (iVar2 != 0 && (*(int *)(iVar2 + 0x54) == 0));
        iVar2 = *(int *)(iVar2 + 100)) {
    }
    if (iVar2 != 0) {
      uVar3 = *(undefined4 *)(iVar2 + 0x54);
    }
  }
  return uVar3;
}

