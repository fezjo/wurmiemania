// 00876aa4 FUN_00876aa4 size=219

undefined4 FUN_00876aa4(int *param_1,undefined4 param_2,undefined4 param_3)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  
  if ((*(int *)(param_1[6] + 8) == 0) || (DAT_00876b80 != *(char *)((int)param_1 + 0x21))) {
    FUN_008769d0(param_1);
    iVar2 = (**(code **)(*(int *)param_1[9] + 0x24))();
    if ((iVar2 != 0x8513) || (*PTR_DAT_008c4054 != '\0')) {
      if (iVar2 == 0x8513) {
        iVar2 = FUN_00803d34((int *)param_1[9],(int)PTR_PTR_008728e4);
        iVar3 = FUN_0087573c(iVar2,0);
        iVar3 = FUN_0082819c(iVar3);
        bVar1 = false;
        if (0 < iVar3) {
          uVar6 = 0;
          do {
            iVar4 = FUN_0087573c(iVar2,uVar6);
            iVar5 = FUN_0082819c(iVar4);
            if ((iVar3 == iVar5) && (iVar4 = FUN_008281b4(iVar4), iVar3 == iVar4)) {
              bVar1 = true;
            }
            else {
              bVar1 = false;
            }
          } while ((bVar1) && (uVar6 = uVar6 + 1, (char)uVar6 != '\x06'));
        }
        if (bVar1) {
          iVar2 = 0x8515;
          do {
            (**(code **)(*param_1 + 0x18))(param_1,iVar2);
            iVar2 = iVar2 + 1;
          } while (iVar2 != 0x851b);
        }
      }
      else {
        (**(code **)(*param_1 + 0x18))(param_1,iVar2,*param_1,param_3);
      }
    }
  }
  return *(undefined4 *)(param_1[6] + 8);
}

