// 00895d90 FUN_00895d90 size=1

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00895d90(int param_1)

{
  uint uVar1;
  uint uVar2;
  int *piVar3;
  undefined4 uVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined4 extraout_ECX_12;
  undefined4 extraout_ECX_13;
  undefined4 extraout_ECX_14;
  undefined4 extraout_ECX_15;
  undefined4 extraout_ECX_16;
  undefined4 extraout_ECX_17;
  undefined4 extraout_ECX_18;
  undefined4 extraout_ECX_19;
  undefined4 extraout_ECX_20;
  undefined4 extraout_ECX_21;
  undefined4 extraout_ECX_22;
  undefined4 extraout_ECX_23;
  undefined4 extraout_ECX_24;
  undefined4 extraout_ECX_25;
  undefined4 extraout_ECX_26;
  undefined4 extraout_ECX_27;
  undefined4 extraout_ECX_28;
  undefined4 extraout_ECX_29;
  undefined4 extraout_ECX_30;
  undefined4 extraout_ECX_31;
  undefined4 extraout_ECX_32;
  undefined4 extraout_ECX_33;
  undefined4 extraout_ECX_34;
  undefined4 extraout_ECX_35;
  undefined4 extraout_ECX_36;
  undefined4 extraout_ECX_37;
  undefined4 extraout_ECX_38;
  undefined4 extraout_ECX_39;
  undefined4 extraout_ECX_40;
  undefined4 extraout_ECX_41;
  undefined4 extraout_ECX_42;
  undefined4 extraout_ECX_43;
  undefined4 extraout_ECX_44;
  undefined4 extraout_ECX_45;
  uint extraout_EDX;
  uint extraout_EDX_00;
  uint extraout_EDX_01;
  uint extraout_EDX_02;
  uint extraout_EDX_03;
  uint extraout_EDX_04;
  uint extraout_EDX_05;
  uint extraout_EDX_06;
  uint extraout_EDX_07;
  int extraout_EDX_08;
  int extraout_EDX_09;
  int iVar5;
  uint extraout_EDX_10;
  uint extraout_EDX_11;
  undefined4 extraout_EDX_12;
  undefined4 extraout_EDX_13;
  undefined4 extraout_EDX_14;
  undefined4 extraout_EDX_15;
  undefined4 extraout_EDX_16;
  uint uStack_c;
  
  FUN_0088392c(*(int *)(param_1 + 0x304),'\0');
  DAT_0092d37d = 1;
  DAT_0092d37e = 1;
  FUN_00804988(&DAT_0092d358,(undefined4 *)"                                 ");
  FUN_00804988(&DAT_0092d35c,
               (undefined4 *)
               "welcome to wurmiemania the ultimate worms deathmatch experience           click the setup menu item to prepare your worms           click one of the deathmatch menu items to start the game           good luck"
              );
  FUN_00804988(&DAT_0092d360,
               (undefined4 *)
               "you can use the following worms       traveller can go through another worms     speeder can go faster     stopper can stop other players     warper can teleport itself from the edge of the screen     reverser "
              );
  FUN_00804988(&DAT_0092d364,
               (undefined4 *)
               "can move from its tail   killer can shoot a fireball     laser shooter can shoot four laser fires     multiplier and reproducer can multiply themselves     virus infester can unleash viruses     repeller can repell "
              );
  FUN_00804988(&DAT_0092d368,
               (undefined4 *)
               "other players     rocket launcher can launch a rocket which pursues the enemy     atomic bomber can fire an atomic bomb     erector can interconnect the starting position with the current position     teleporter can teleport "
              );
  FUN_00804988(&DAT_0092d36c,
               (undefined4 *)"itself to a random location     shooter can fire seven shots");
  FUN_00804988(&DAT_0092d370,
               (undefined4 *)"     infernal can use infernal fire     thicker can become thick");
  FUN_00804988(&DAT_0092d374,
               (undefined4 *)
               "     pauser can stop itself     virus controller can unleash and control viruses");
  FUN_00804cb4(&DAT_0092d378,8);
  DAT_0092d198 = 0;
  DAT_0092d188 = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX);
  DAT_0092d18c = FUN_00829cd0((int *)PTR_PTR_00823e9c,'\x01',extraout_ECX_00);
  FUN_008953f4();
  uStack_c = 0;
  uVar4 = extraout_ECX_01;
  do {
    uVar1 = FUN_00803b54((int *)PTR_PTR_00817348,'\x01',uVar4);
    uVar4 = extraout_ECX_02;
    uVar2 = uStack_c;
    if (0x7f < uStack_c) {
      uVar1 = thunk_FUN_00802898(uVar1);
      uVar4 = extraout_ECX_03;
      uVar2 = extraout_EDX;
    }
    *(uint *)(&DAT_008c87b8 + uVar2 * 4) = uVar1;
    uStack_c = uStack_c + 1;
  } while (uStack_c != 0x80);
  uStack_c = 0;
  do {
    uVar1 = FUN_00803b54((int *)PTR_PTR_00817348,'\x01',uVar4);
    uVar4 = extraout_ECX_04;
    uVar2 = uStack_c;
    if (0x1f < uStack_c) {
      uVar1 = thunk_FUN_00802898(uVar1);
      uVar4 = extraout_ECX_05;
      uVar2 = extraout_EDX_00;
    }
    *(uint *)(&DAT_008c89b8 + uVar2 * 4) = uVar1;
    uStack_c = uStack_c + 1;
  } while (uStack_c != 0x20);
  uStack_c = 0;
  do {
    uVar2 = uStack_c;
    if (0x3c8ff < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
      uVar4 = extraout_ECX_06;
    }
    (&DAT_008c8a54)[uVar2] = 0xff;
    uStack_c = uStack_c + 1;
  } while (uStack_c != 0x3c900);
  DAT_009054b0 = FUN_00894904((int *)PTR_DAT_00894578,'\x01',uVar4);
  DAT_0092d0d4 = FUN_00894904((int *)PTR_DAT_00894578,'\x01',extraout_ECX_07);
  DAT_0092d0d8 = FUN_00894904((int *)PTR_DAT_00894578,'\x01',extraout_ECX_08);
  DAT_0092d0dc = FUN_00894904((int *)PTR_DAT_00894578,'\x01',extraout_ECX_09);
  DAT_0092d0e0 = FUN_00894904((int *)PTR_DAT_00894578,'\x01',extraout_ECX_10);
  FUN_00839850(DAT_008c87b4,0x80);
  FUN_0083982c(DAT_008c87b4,0x80);
  FUN_00839850((int *)DAT_008c87b4[0xbe],0);
  FUN_0083982c((int *)DAT_008c87b4[0xbe],0);
  FUN_00839878((int *)DAT_008c87b4[0xbe],0x280);
  FUN_0083989c((int *)DAT_008c87b4[0xbe],0x1e0);
  FUN_00839878(DAT_008c87b4,0x280);
  FUN_0083989c(DAT_008c87b4,0x1e0);
  FUN_00852c28(DAT_008c87b4,0x280);
  FUN_00852c58(DAT_008c87b4,0x1e0);
  FUN_00853608((int)DAT_008c87b4,'\0');
  FUN_008409a8((int)DAT_008c87b4,0);
  DAT_0092d139 = 0;
  DAT_0092d12c = 0;
  FUN_0088f8e0(*(int *)(param_1 + 0x2fc),'\x01');
  FUN_00839850(DAT_008c87b4,0);
  FUN_0083982c(DAT_008c87b4,0);
  _DAT_008c8a3c = 0;
  _DAT_008c8a40 = 0;
  FUN_00802ad0();
  uStack_c = 0;
  uVar4 = extraout_ECX_11;
  do {
    uVar2 = uStack_c;
    if (0xff < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
      uVar4 = extraout_ECX_12;
    }
    (&DAT_009053a4)[uVar2] = 0;
    uStack_c = uStack_c + 1;
  } while (uStack_c != 0x100);
  DAT_00905354 = 100;
  uStack_c = 0;
  do {
    piVar3 = FUN_00897058((int *)PTR_DAT_008950ac,'\x01',uVar4);
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
      uVar2 = extraout_EDX_01;
    }
    (&DAT_00905370)[uVar2] = (int)piVar3;
    piVar3 = FUN_00893574((int *)PTR_PTR_008930fc,'\x01',DAT_008c87b4);
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
      uVar2 = extraout_EDX_02;
    }
    *(int **)((&DAT_00905370)[uVar2] + 0x120c) = piVar3;
    piVar3 = FUN_00893574((int *)PTR_PTR_008930fc,'\x01',DAT_008c87b4);
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
      uVar2 = extraout_EDX_03;
    }
    *(int **)((&DAT_00905370)[uVar2] + 0x1210) = piVar3;
    piVar3 = FUN_0086f58c((int *)PTR_PTR_0086efd8,'\x01',DAT_008c87b4[0xc4]);
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
      uVar2 = extraout_EDX_04;
    }
    *(int **)((&DAT_00905370)[uVar2] + 0x121c) = piVar3;
    piVar3 = FUN_0086f58c((int *)PTR_PTR_0086efd8,'\x01',DAT_008c87b4[0xc4]);
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
      uVar2 = extraout_EDX_05;
    }
    *(int **)((&DAT_00905370)[uVar2] + 0x1220) = piVar3;
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
    }
    piVar3 = FUN_00893d74((int *)PTR_PTR_00893480,'\x01',*(int **)((&DAT_00905370)[uVar2] + 0x121c))
    ;
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
      uVar2 = extraout_EDX_06;
    }
    *(int **)((&DAT_00905370)[uVar2] + 0x1224) = piVar3;
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
    }
    piVar3 = FUN_00893d74((int *)PTR_PTR_00893480,'\x01',*(int **)((&DAT_00905370)[uVar2] + 0x1220))
    ;
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
      uVar2 = extraout_EDX_07;
    }
    *(int **)((&DAT_00905370)[uVar2] + 0x1228) = piVar3;
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
    }
    iVar5 = *(int *)((&DAT_00905370)[uVar2] + 0x120c);
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
      iVar5 = extraout_EDX_08;
    }
    FUN_00893fbc(*(int *)((&DAT_00905370)[uVar2] + 0x1224),iVar5);
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
    }
    iVar5 = *(int *)((&DAT_00905370)[uVar2] + 0x1210);
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
      iVar5 = extraout_EDX_09;
    }
    FUN_00893fbc(*(int *)((&DAT_00905370)[uVar2] + 0x1228),iVar5);
    uVar2 = uStack_c;
    uVar4 = extraout_ECX_13;
    if (0xc < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
      uVar4 = extraout_ECX_14;
    }
    iVar5 = *(int *)((&DAT_00905370)[uVar2] + 0x120c);
    FUN_00893794(iVar5,*(int *)(param_1 + 0x304),uVar4);
    *(undefined4 *)(iVar5 + 0x70) = 0x41000000;
    *(undefined4 *)(iVar5 + 0x58) = 0;
    *(undefined4 *)(iVar5 + 0x50) = 0x3f800000;
    *(undefined4 *)(iVar5 + 0x74) = 0x40a00000;
    FUN_0087418c(*(int **)(iVar5 + 0x68),3,extraout_ECX_15,1.0);
    FUN_0087418c(*(int **)(iVar5 + 0x68),0,extraout_ECX_16,1.0);
    FUN_0087418c(*(int **)(iVar5 + 0x68),2,extraout_ECX_17,0.0);
    FUN_0087418c(*(int **)(iVar5 + 0x68),1,extraout_ECX_18,1.0);
    FUN_0087418c(*(int **)(iVar5 + 0x6c),3,extraout_ECX_19,1.0);
    FUN_0087418c(*(int **)(iVar5 + 0x6c),0,extraout_ECX_20,1.0);
    FUN_0087418c(*(int **)(iVar5 + 0x6c),2,extraout_ECX_21,0.0);
    FUN_0087418c(*(int **)(iVar5 + 0x6c),1,extraout_ECX_22,0.0);
    FUN_00893814(iVar5,0x30);
    *(undefined4 *)(iVar5 + 0x4c) = 0x40e00000;
    *(undefined1 *)(iVar5 + 0x78) = 1;
    uVar2 = uStack_c;
    uVar4 = extraout_ECX_23;
    if (0xc < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
      uVar4 = extraout_ECX_24;
    }
    iVar5 = *(int *)((&DAT_00905370)[uVar2] + 0x1210);
    FUN_00893794(iVar5,*(int *)(param_1 + 0x304),uVar4);
    *(undefined4 *)(iVar5 + 0x70) = 0x41000000;
    *(undefined4 *)(iVar5 + 0x58) = 0;
    *(undefined4 *)(iVar5 + 0x50) = 0x3f800000;
    *(undefined4 *)(iVar5 + 0x74) = 0x40a00000;
    FUN_0087418c(*(int **)(iVar5 + 0x68),3,extraout_ECX_25,1.0);
    FUN_0087418c(*(int **)(iVar5 + 0x68),0,extraout_ECX_26,1.0);
    FUN_0087418c(*(int **)(iVar5 + 0x68),2,extraout_ECX_27,0.0);
    FUN_0087418c(*(int **)(iVar5 + 0x68),1,extraout_ECX_28,1.0);
    FUN_0087418c(*(int **)(iVar5 + 0x6c),3,extraout_ECX_29,1.0);
    FUN_0087418c(*(int **)(iVar5 + 0x6c),0,extraout_ECX_30,0.0);
    FUN_0087418c(*(int **)(iVar5 + 0x6c),2,extraout_ECX_31,0.0);
    FUN_0087418c(*(int **)(iVar5 + 0x6c),1,extraout_ECX_32,1.0);
    FUN_00893814(iVar5,0x30);
    *(undefined4 *)(iVar5 + 0x4c) = 0x40e00000;
    *(undefined1 *)(iVar5 + 0x78) = 1;
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
    }
    piVar3 = (int *)FUN_0087ec28(*(int **)((&DAT_00905370)[uVar2] + 0x1214));
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
      uVar2 = extraout_EDX_10;
    }
    FUN_0086fa9c(piVar3,*(int **)((&DAT_00905370)[uVar2] + 0x1224));
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      uVar2 = thunk_FUN_00802898(uStack_c);
    }
    piVar3 = (int *)FUN_0087ec28(*(int **)((&DAT_00905370)[uVar2] + 0x1218));
    uVar2 = uStack_c;
    if (0xc < uStack_c) {
      piVar3 = (int *)thunk_FUN_00802898((uint)piVar3);
      uVar2 = extraout_EDX_11;
    }
    FUN_0086fa9c(piVar3,*(int **)((&DAT_00905370)[uVar2] + 0x1228));
    uStack_c = uStack_c + 1;
    uVar4 = extraout_ECX_33;
  } while (uStack_c != 0xd);
  *(undefined4 *)(DAT_00905370 + 0x4c) = 0xff00;
  *(undefined4 *)(DAT_00905374 + 0x4c) = 0xff;
  *(undefined4 *)(DAT_00905378 + 0x4c) = 0xff0000;
  *(undefined4 *)(DAT_0090537c + 0x4c) = 0xffff00;
  *(undefined4 *)(DAT_00905380 + 0x4c) = 0xffff;
  *(undefined4 *)(DAT_00905384 + 0x4c) = 0xff00ff;
  *(undefined4 *)(DAT_00905388 + 0x4c) = 0x80ff00;
  *(undefined4 *)(DAT_0090538c + 0x4c) = 0xff8000;
  *(undefined **)(DAT_00905390 + 0x4c) = &DAT_00808080;
  *(undefined4 *)(DAT_00905394 + 0x4c) = 0x80ff;
  *(undefined4 *)(DAT_00905398 + 0x4c) = 0x8000ff;
  *(undefined4 *)(DAT_0090539c + 0x4c) = 0xff0080;
  *(undefined4 *)(DAT_009053a0 + 0x4c) = 0xffffff;
  FUN_008bd834();
  DAT_0092d184 = (int *)FUN_00803d80((int *)DAT_008c87b4[0xc4],PTR_PTR_0088e490,extraout_ECX_34);
  FUN_00888cbc(DAT_0092d184,extraout_EDX_12,extraout_ECX_35,296.0);
  FUN_00888ce4(DAT_0092d184,extraout_EDX_13,extraout_ECX_36,80.0);
  FUN_0086cdb8((int *)DAT_0092d184[0x11],0,extraout_ECX_37,0x43a00000);
  FUN_0086cdb8((int *)DAT_0092d184[0x11],1,extraout_ECX_38,0x43000000);
  (**(code **)(*DAT_0092d184 + 0x3c))(DAT_0092d184,0);
  DAT_009054a8 = (int *)FUN_00803d80((int *)DAT_008c87b4[0xc4],PTR_PTR_0088e490,extraout_ECX_39);
  FUN_00888ce4(DAT_009054a8,extraout_EDX_14,extraout_ECX_40,256.0);
  FUN_00888cbc(DAT_009054a8,extraout_EDX_15,extraout_ECX_41,256.0);
  FUN_0086cdb8((int *)DAT_009054a8[0x11],0,extraout_ECX_42,0x43a00000);
  FUN_0086cdb8((int *)DAT_009054a8[0x11],1,extraout_ECX_43,0x43000000);
  FUN_0086cdb8((int *)DAT_009054a8[0x11],0,extraout_ECX_44,0x453b8000);
  FUN_008b0164();
  FUN_008b996c();
  FUN_008c0b74();
  FUN_008c0d28();
  uVar4 = FUN_008ba2e4();
  FUN_008c02c0(uVar4,extraout_EDX_16);
  FUN_008c0358();
  DAT_009054ac = (int *)FUN_00803d80((int *)DAT_008c87b4[0xc4],PTR_PTR_0088e490,extraout_ECX_45);
  (**(code **)(*DAT_009054ac + 0x3c))(DAT_009054ac,0);
  FUN_008777fc(DAT_009054ac[0x24],DAT_008c87b4[199]);
  FUN_0087783c(DAT_009054ac[0x24],(uint *)"mania");
  (**(code **)(*DAT_009054ac + 0x3c))(DAT_009054ac,0);
  DAT_009054c4 = 0;
  FUN_008b9ae4();
  FUN_0088392c(*(int *)(param_1 + 0x304),'\x01');
  return;
}

