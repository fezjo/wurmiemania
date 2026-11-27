// 0087f1fc FUN_0087f1fc size=126

void FUN_0087f1fc(int param_1,int param_2,undefined4 param_3)

{
  int *piVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = *(int *)(param_1 + 0xc);
  if (-1 < iVar3 + -1) {
    iVar4 = 0;
    do {
      piVar1 = (int *)FUN_0086f9d0(param_1,iVar4);
      uVar2 = FUN_00803d10(piVar1,(int)PTR_PTR_0087a644);
      if ((char)uVar2 == '\0') {
        if (param_2 != 0) {
          uVar2 = FUN_00803d10(piVar1,DAT_008c20d0);
          if ((char)uVar2 != '\0') {
            FUN_00868c54(*(int *)(param_2 + 0x24),piVar1);
          }
        }
      }
      else {
        (**(code **)(*piVar1 + 0x34))(piVar1,param_2,param_3);
      }
      iVar4 = iVar4 + 1;
      iVar3 = iVar3 + -1;
    } while (iVar3 != 0);
  }
  return;
}

