// 00868364 FUN_00868364 size=273

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00868364(int param_1,int *param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  UINT UVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  int iVar7;
  
  UVar3 = FUN_00804bf4(param_1);
  if (UVar3 == 0) {
    FUN_00805040(param_2);
  }
  else {
    FUN_00805288(param_2,UVar3);
    uVar6 = 1;
    iVar7 = 1;
    while (uVar6 <= UVar3) {
      iVar4 = 0;
      pbVar1 = (byte *)(param_1 + -1 + uVar6);
      for (uVar5 = (uint)(ushort)(byte)(&DAT_008c33ec)[*pbVar1]; uVar5 != 0; uVar5 = uVar5 - 1) {
        pbVar2 = (byte *)(param_1 + -1 + uVar6);
        uVar6 = uVar6 + 1;
        iVar4 = (iVar4 + (uint)*pbVar2) * 0x40;
      }
      pbVar2 = (byte *)(param_1 + -1 + uVar6);
      uVar6 = uVar6 + 1;
      uVar5 = (iVar4 + (uint)*pbVar2) -
              *(int *)(&DAT_008c34ec + (uint)(ushort)(byte)(&DAT_008c33ec)[*pbVar1] * 4);
      if (DAT_008c3504 < uVar5) {
        if (DAT_008c3508 < uVar5) {
          *(undefined2 *)(*param_2 + -2 + iVar7 * 2) = DAT_008c350c;
          iVar7 = iVar7 + 1;
        }
        else {
          uVar5 = uVar5 - _DAT_008c3514;
          *(short *)(*param_2 + -2 + iVar7 * 2) =
               (short)(uVar5 >> ((byte)DAT_008c3510 & 0x1f)) + _DAT_008c351c;
          *(ushort *)(*param_2 + -2 + (iVar7 + 1) * 2) =
               ((ushort)uVar5 & _DAT_008c3518) + _DAT_008c3520;
          iVar7 = iVar7 + 2;
        }
      }
      else {
        *(short *)(*param_2 + -2 + iVar7 * 2) = (short)uVar5;
        iVar7 = iVar7 + 1;
      }
    }
    FUN_00805288(param_2,iVar7 - 1);
  }
  return;
}

