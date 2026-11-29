// license:BSD-3-Clause
// copyright-holders:Olivier Galibert
//
// The NMOS 6502's opcodes, a bus cycle a line, made by tools/a7800/m6502gen.py
// from MAME 0.288's src/devices/cpu/m6502/om6502.lst and dm6502.lst
// ("Verified with visual6502"). Don't edit: run the script again.

static M6502_HOT void adc_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void adc_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void adc_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void adc_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void adc_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 7:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	}
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void adc_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	do_adc(C.TMP);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void adc_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void adc_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void and_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void and_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void and_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void and_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	C.A &= C.TMP;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void and_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void and_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 7:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	}
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void and_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void and_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void asl_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void asl_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void asl_acc_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.A = do_asl(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void asl_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void asl_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void bcc_rel_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	if(!(C.P & F_C)) {
	/* fallthrough */
case 3:
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
	/* fallthrough */
case 5:
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void bcs_rel_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	if(C.P & F_C) {
	/* fallthrough */
case 3:
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
	/* fallthrough */
case 5:
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void beq_rel_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	if(C.P & F_Z) {
	/* fallthrough */
case 3:
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
	/* fallthrough */
case 5:
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void bit_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	do_bit(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void bit_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	do_bit(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void bmi_rel_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	if(C.P & F_N) {
	/* fallthrough */
case 3:
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
	/* fallthrough */
case 5:
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void bne_rel_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	if(!(C.P & F_Z)) {
	/* fallthrough */
case 3:
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
	/* fallthrough */
case 5:
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void bpl_rel_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	if(!(C.P & F_N)) {
	/* fallthrough */
case 3:
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
	/* fallthrough */
case 5:
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void brk_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	// The 6502 bug when a nmi occurs in a brk is reproduced (case !irq_taken && nmi_pending)
	if(C.irq_taken) {
	/* fallthrough */
case 1:
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	} else {
	/* fallthrough */
case 3:
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
		C.PC++;
	}
	/* fallthrough */
case 5:
	M_WR(C.SP, C.PC >> 8);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	dec_SP();
	/* fallthrough */
case 7:
	M_WR(C.SP, C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	dec_SP();
	/* fallthrough */
case 9:
	M_WR(C.SP, C.irq_taken ? C.P & ~F_B : C.P);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	dec_SP();
	if(C.nmi_pending) {
		(void)0;
	/* fallthrough */
case 11:
		C.PC = M_RDARG(0xfffa);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	/* fallthrough */
case 13:
		C.PC = set_h(C.PC, M_RDARG(0xfffb));
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
		C.nmi_pending = false;
	} else {
		if(C.irq_taken)
			(void)0;
	/* fallthrough */
case 15:
		C.PC = M_RDARG(0xfffe);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	/* fallthrough */
case 17:
		C.PC = set_h(C.PC, M_RDARG(0xffff));
	if(--C.icount <= 0) { C.inst_substate = 18; return; }
	/* fallthrough */
case 18:;
	}
	C.irq_taken = false;
	C.P |= F_I; // Do *not* move after the prefetch
	prefetch_start();
	/* fallthrough */
case 19:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 20; return; }
	/* fallthrough */
case 20:;
	prefetch_end();
	C.inst_state = -1;
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void bvc_rel_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	if(!(C.P & F_V)) {
	/* fallthrough */
case 3:
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
	/* fallthrough */
case 5:
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void bvs_rel_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	if(C.P & F_V) {
	/* fallthrough */
case 3:
		M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
		if(page_changing(C.PC, (int8_t)(C.TMP))) {
	/* fallthrough */
case 5:
			M_RDARG(set_l(C.PC, C.PC+(int8_t)(C.TMP)));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
		}
		C.PC += (int8_t)(C.TMP);
	}
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void clc_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.P &= ~F_C;
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cld_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.P &= ~F_D;
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cli_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	C.P &= ~F_I; // Do *not* move it before the prefetch
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void clv_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.P &= ~F_V;
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cmp_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cmp_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cmp_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cmp_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cmp_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 7:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	}
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cmp_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	do_cmp(C.A, C.TMP);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cmp_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cmp_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cpx_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	do_cmp(C.X, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cpx_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	do_cmp(C.X, C.TMP);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cpx_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	do_cmp(C.X, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cpy_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	do_cmp(C.Y, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cpy_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	do_cmp(C.Y, C.TMP);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void cpy_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	do_cmp(C.Y, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dec_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2--;
	set_nz(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dec_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2--;
	set_nz(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dec_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2--;
	set_nz(C.TMP2);
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dec_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2--;
	set_nz(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dex_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.X--;
	set_nz(C.X);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dey_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.Y--;
	set_nz(C.Y);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void eor_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void eor_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void eor_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void eor_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void eor_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 7:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	}
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void eor_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	C.A ^= C.TMP;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void eor_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void eor_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void inc_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2++;
	set_nz(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void inc_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2++;
	set_nz(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void inc_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2++;
	set_nz(C.TMP2);
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void inc_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2++;
	set_nz(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void inx_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.X++;
	set_nz(C.X);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void iny_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.Y++;
	set_nz(C.Y);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void jmp_adr_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC = C.TMP;
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void jmp_ind_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.PC = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.PC = set_h(C.PC, M_RD(set_l(C.TMP, C.TMP+1)));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void jsr_adr_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.SP, C.PC>>8);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	dec_SP();
	/* fallthrough */
case 7:
	M_WR(C.SP, C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	dec_SP();
	/* fallthrough */
case 9:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.PC = C.TMP;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lda_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.A = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lda_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	/* fallthrough */
case 7:
	C.A = M_RD(C.TMP + C.X);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lda_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	/* fallthrough */
case 7:
	C.A = M_RD(C.TMP + C.Y);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lda_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.A = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lda_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 7:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	}
	/* fallthrough */
case 9:
	C.A = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lda_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.A = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lda_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.A = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lda_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.A = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ldx_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	set_nz(C.X);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ldx_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	/* fallthrough */
case 7:
	C.X = M_RD(C.TMP + C.Y);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	set_nz(C.X);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ldx_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.X = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	set_nz(C.X);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ldx_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	set_nz(C.X);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ldx_zpy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.X = M_RD((uint8_t)(C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	set_nz(C.X);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ldy_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.Y = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	set_nz(C.Y);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ldy_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.Y = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	set_nz(C.Y);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ldy_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.Y = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	set_nz(C.Y);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ldy_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.Y = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	set_nz(C.Y);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ldy_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.Y = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	set_nz(C.Y);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lsr_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lsr_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lsr_acc_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.A = do_lsr(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lsr_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lsr_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void nop_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ora_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ora_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ora_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ora_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	C.A |= C.TMP;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ora_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ora_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 7:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	}
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ora_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ora_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void pha_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	/* fallthrough */
case 3:
	M_WR(C.SP, C.A);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	dec_SP();
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void php_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	/* fallthrough */
case 3:
	M_WR(C.SP, C.P);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	dec_SP();
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void pla_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	/* fallthrough */
case 3:
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	inc_SP();
	/* fallthrough */
case 5:
	C.A = M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void plp_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	/* fallthrough */
case 3:
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	inc_SP();
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.SP) | (F_B|F_E);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	C.P = C.TMP; // Do *not* move it before the prefetch
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rol_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rol_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rol_acc_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.A = do_rol(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rol_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rol_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ror_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ror_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ror_acc_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.A = do_ror(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ror_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ror_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rti_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	/* fallthrough */
case 3:
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	inc_SP();
	/* fallthrough */
case 5:
	C.P = M_RD(C.SP) | (F_B|F_E);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	inc_SP();
	/* fallthrough */
case 7:
	C.PC = M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	inc_SP();
	/* fallthrough */
case 9:
	C.PC = set_h(C.PC, M_RD(C.SP));
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rts_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	/* fallthrough */
case 3:
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	inc_SP();
	/* fallthrough */
case 5:
	C.PC = M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	inc_SP();
	/* fallthrough */
case 7:
	C.PC = set_h(C.PC, M_RD(C.SP));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.PC++;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sbc_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sbc_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sbc_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sbc_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sbc_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 7:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	}
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sbc_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	do_sbc(C.TMP);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sbc_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sbc_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sec_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.P |= F_C;
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sed_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.P |= F_D;
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sei_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	C.P |= F_I; // Do *not* move it before the prefetch
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sta_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.A);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sta_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP+C.X, C.A);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sta_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP+C.Y, C.A);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sta_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.A);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sta_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP+C.Y, C.A);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sta_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_WR(C.TMP, C.A);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sta_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR((uint8_t)(C.TMP+C.X), C.A);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void stx_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.X);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void stx_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_WR(C.TMP, C.X);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void stx_zpy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR((uint8_t)(C.TMP+C.Y), C.X);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sty_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.Y);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sty_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_WR(C.TMP, C.Y);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sty_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR((uint8_t)(C.TMP+C.X), C.Y);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void tax_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.X = C.A;
	set_nz(C.X);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void tay_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.Y = C.A;
	set_nz(C.Y);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void tsx_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.X = C.SP;
	set_nz(C.X);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void txa_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.A = C.X;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void txs_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.SP = set_l(C.SP, C.X);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void tya_imp_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.A = C.Y;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void reset_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	/* fallthrough */
case 3:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	dec_SP();
	/* fallthrough */
case 7:
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	dec_SP();
	/* fallthrough */
case 9:
	M_RD(C.SP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	dec_SP();
	C.P |= F_I;
	/* fallthrough */
case 11:
	C.PC = M_RDARG(0xfffc);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	/* fallthrough */
case 13:
	C.PC = set_h(C.PC, M_RDARG(0xfffd));
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	C.inst_state = -1;
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dcp_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2--;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dcp_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2--;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dcp_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2--;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dcp_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2--;
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dcp_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP += C.Y;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2--;
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dcp_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2--;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void dcp_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2--;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_cmp(C.A, C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void isb_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2++;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void isb_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2++;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void isb_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2++;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void isb_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2++;
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void isb_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP += C.Y;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2++;
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void isb_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2++;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void isb_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2++;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_sbc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lax_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.A = C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lax_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	/* fallthrough */
case 7:
	C.A = C.X = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lax_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.A = C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lax_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 7:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	}
	/* fallthrough */
case 9:
	C.A = C.X = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lax_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.A = C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lax_zpy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.Y);
	/* fallthrough */
case 5:
	C.A = C.X = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rla_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rla_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rla_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rla_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rla_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP += C.Y;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rla_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rla_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_rol(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A &= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rra_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rra_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rra_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rra_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rra_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP += C.Y;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rra_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void rra_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_ror(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	do_adc(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sax_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	C.TMP2 = C.A & C.X;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sax_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = C.A & C.X;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sax_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	C.TMP2 = C.A & C.X;
	/* fallthrough */
case 3:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sax_zpy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.Y);
	C.TMP2 = C.A & C.X;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sbx_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	C.X &= C.A;
	if(C.X < C.TMP2)
		C.P &= ~F_C;
	else
		C.P |= F_C;
	C.X -= C.TMP2;
	set_nz(C.X);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sha_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = C.A & C.X & ((C.TMP >> 8)+1);
	if(page_changing(C.TMP, C.Y))
		C.TMP = set_h(C.TMP+C.Y, C.TMP2);
	else
		C.TMP += C.Y;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sha_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = C.A & C.X & ((C.TMP >> 8)+1);
	if(page_changing(C.TMP, C.Y))
		C.TMP = set_h(C.TMP+C.Y, C.TMP2);
	else
		C.TMP += C.Y;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void shs_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.SP = set_l(C.SP, C.A & C.X);
	C.TMP2 = C.A & C.X & ((C.TMP >> 8)+1);
	if(page_changing(C.TMP, C.Y))
		C.TMP = set_h(C.TMP+C.Y, C.TMP2);
	else
		C.TMP += C.Y;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void shx_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = C.X & ((C.TMP >> 8)+1);
	if(page_changing(C.TMP, C.Y))
		C.TMP = set_h(C.TMP+C.Y, C.TMP2);
	else
		C.TMP += C.Y;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void shy_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = C.Y & ((C.TMP >> 8)+1);
	if(page_changing(C.TMP, C.X))
		C.TMP = set_h(C.TMP+C.X, C.TMP2);
	else
		C.TMP += C.X;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void slo_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void slo_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void slo_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void slo_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void slo_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP += C.Y;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void slo_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void slo_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_asl(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A |= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sre_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sre_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.X;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sre_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP += C.Y;
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 13:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sre_idx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP2 += C.X;
	/* fallthrough */
case 5:
	C.TMP = M_RD(C.TMP2 & 0xff);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sre_idy_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP2 = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = M_RD(C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	C.TMP = set_h(C.TMP, M_RD((C.TMP2+1) & 0xff));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP += C.Y;
	/* fallthrough */
case 9:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	/* fallthrough */
case 11:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 13:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 14; return; }
	/* fallthrough */
case 14:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 15:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 16; return; }
	/* fallthrough */
case 16:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sre_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void sre_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.TMP = (uint8_t)(C.TMP+C.X);
	/* fallthrough */
case 5:
	C.TMP2 = M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.TMP2 = do_lsr(C.TMP2);
	/* fallthrough */
case 9:
	M_WR(C.TMP, C.TMP2);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	C.A ^= C.TMP2;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 11:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 12; return; }
	/* fallthrough */
case 12:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void anc_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	C.A &= C.TMP;
	set_nz(C.A);
	if(C.A & 0x80)
		C.P |= F_C;
	else
		C.P &= ~F_C;
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void ane_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	C.A &= C.TMP & C.X;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void asr_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	C.A = do_lsr(C.A & C.TMP);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void arr_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	C.A &= C.TMP;
	do_arr();
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void las_aby_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.Y)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.Y));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	/* fallthrough */
case 7:
	C.TMP2 = M_RD(C.TMP+C.Y);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	C.A = C.TMP2 | 0x51;
	C.X = 0xff;
	set_nz(C.TMP2);
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void lxa_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.A = C.X = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	set_nz(C.A);
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void nop_aba_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	/* fallthrough */
case 5:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void nop_abx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	C.TMP = set_h(C.TMP, M_RDPC());
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	C.PC++;
	if(page_changing(C.TMP, C.X)) {
	/* fallthrough */
case 5:
		M_RD(set_l(C.TMP, C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	}
	/* fallthrough */
case 7:
	M_RD(C.TMP + C.X);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_start();
	/* fallthrough */
case 9:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void nop_imm_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	prefetch_start();
	/* fallthrough */
case 3:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void nop_zpg_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	prefetch_start();
	/* fallthrough */
case 5:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void nop_zpx_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	C.TMP = M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(C.TMP);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_RD((uint8_t)(C.TMP+C.X));
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	prefetch_start();
	/* fallthrough */
case 7:
	C.IR = M_RDOP(C.PC);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	prefetch_end();
	break;
	}
	C.inst_substate = 0;
}

static M6502_HOT void kil_non_partial(void)
{
	switch(C.inst_substate) {
case 0:
	/* fallthrough */
case 1:
	M_RDPC();
	if(--C.icount <= 0) { C.inst_substate = 2; return; }
	/* fallthrough */
case 2:;
	C.PC++;
	/* fallthrough */
case 3:
	M_RD(0xffff);
	if(--C.icount <= 0) { C.inst_substate = 4; return; }
	/* fallthrough */
case 4:;
	/* fallthrough */
case 5:
	M_RD(0xfffe);
	if(--C.icount <= 0) { C.inst_substate = 6; return; }
	/* fallthrough */
case 6:;
	/* fallthrough */
case 7:
	M_RD(0xfffe);
	if(--C.icount <= 0) { C.inst_substate = 8; return; }
	/* fallthrough */
case 8:;
	for(;;) {
	/* fallthrough */
case 9:
		M_RD(0xffff);
	if(--C.icount <= 0) { C.inst_substate = 10; return; }
	/* fallthrough */
case 10:;
	}
	break;
	}
	C.inst_substate = 0;
}

static void (*const m6502_partial[257])(void) = {
	brk_imp_partial,
	ora_idx_partial,
	kil_non_partial,
	slo_idx_partial,
	nop_zpg_partial,
	ora_zpg_partial,
	asl_zpg_partial,
	slo_zpg_partial,
	php_imp_partial,
	ora_imm_partial,
	asl_acc_partial,
	anc_imm_partial,
	nop_aba_partial,
	ora_aba_partial,
	asl_aba_partial,
	slo_aba_partial,
	bpl_rel_partial,
	ora_idy_partial,
	kil_non_partial,
	slo_idy_partial,
	nop_zpx_partial,
	ora_zpx_partial,
	asl_zpx_partial,
	slo_zpx_partial,
	clc_imp_partial,
	ora_aby_partial,
	nop_imp_partial,
	slo_aby_partial,
	nop_abx_partial,
	ora_abx_partial,
	asl_abx_partial,
	slo_abx_partial,
	jsr_adr_partial,
	and_idx_partial,
	kil_non_partial,
	rla_idx_partial,
	bit_zpg_partial,
	and_zpg_partial,
	rol_zpg_partial,
	rla_zpg_partial,
	plp_imp_partial,
	and_imm_partial,
	rol_acc_partial,
	anc_imm_partial,
	bit_aba_partial,
	and_aba_partial,
	rol_aba_partial,
	rla_aba_partial,
	bmi_rel_partial,
	and_idy_partial,
	kil_non_partial,
	rla_idy_partial,
	nop_zpx_partial,
	and_zpx_partial,
	rol_zpx_partial,
	rla_zpx_partial,
	sec_imp_partial,
	and_aby_partial,
	nop_imp_partial,
	rla_aby_partial,
	nop_abx_partial,
	and_abx_partial,
	rol_abx_partial,
	rla_abx_partial,
	rti_imp_partial,
	eor_idx_partial,
	kil_non_partial,
	sre_idx_partial,
	nop_zpg_partial,
	eor_zpg_partial,
	lsr_zpg_partial,
	sre_zpg_partial,
	pha_imp_partial,
	eor_imm_partial,
	lsr_acc_partial,
	asr_imm_partial,
	jmp_adr_partial,
	eor_aba_partial,
	lsr_aba_partial,
	sre_aba_partial,
	bvc_rel_partial,
	eor_idy_partial,
	kil_non_partial,
	sre_idy_partial,
	nop_zpx_partial,
	eor_zpx_partial,
	lsr_zpx_partial,
	sre_zpx_partial,
	cli_imp_partial,
	eor_aby_partial,
	nop_imp_partial,
	sre_aby_partial,
	nop_abx_partial,
	eor_abx_partial,
	lsr_abx_partial,
	sre_abx_partial,
	rts_imp_partial,
	adc_idx_partial,
	kil_non_partial,
	rra_idx_partial,
	nop_zpg_partial,
	adc_zpg_partial,
	ror_zpg_partial,
	rra_zpg_partial,
	pla_imp_partial,
	adc_imm_partial,
	ror_acc_partial,
	arr_imm_partial,
	jmp_ind_partial,
	adc_aba_partial,
	ror_aba_partial,
	rra_aba_partial,
	bvs_rel_partial,
	adc_idy_partial,
	kil_non_partial,
	rra_idy_partial,
	nop_zpx_partial,
	adc_zpx_partial,
	ror_zpx_partial,
	rra_zpx_partial,
	sei_imp_partial,
	adc_aby_partial,
	nop_imp_partial,
	rra_aby_partial,
	nop_abx_partial,
	adc_abx_partial,
	ror_abx_partial,
	rra_abx_partial,
	nop_imm_partial,
	sta_idx_partial,
	nop_imm_partial,
	sax_idx_partial,
	sty_zpg_partial,
	sta_zpg_partial,
	stx_zpg_partial,
	sax_zpg_partial,
	dey_imp_partial,
	nop_imm_partial,
	txa_imp_partial,
	ane_imm_partial,
	sty_aba_partial,
	sta_aba_partial,
	stx_aba_partial,
	sax_aba_partial,
	bcc_rel_partial,
	sta_idy_partial,
	kil_non_partial,
	sha_idy_partial,
	sty_zpx_partial,
	sta_zpx_partial,
	stx_zpy_partial,
	sax_zpy_partial,
	tya_imp_partial,
	sta_aby_partial,
	txs_imp_partial,
	shs_aby_partial,
	shy_abx_partial,
	sta_abx_partial,
	shx_aby_partial,
	sha_aby_partial,
	ldy_imm_partial,
	lda_idx_partial,
	ldx_imm_partial,
	lax_idx_partial,
	ldy_zpg_partial,
	lda_zpg_partial,
	ldx_zpg_partial,
	lax_zpg_partial,
	tay_imp_partial,
	lda_imm_partial,
	tax_imp_partial,
	lxa_imm_partial,
	ldy_aba_partial,
	lda_aba_partial,
	ldx_aba_partial,
	lax_aba_partial,
	bcs_rel_partial,
	lda_idy_partial,
	kil_non_partial,
	lax_idy_partial,
	ldy_zpx_partial,
	lda_zpx_partial,
	ldx_zpy_partial,
	lax_zpy_partial,
	clv_imp_partial,
	lda_aby_partial,
	tsx_imp_partial,
	las_aby_partial,
	ldy_abx_partial,
	lda_abx_partial,
	ldx_aby_partial,
	lax_aby_partial,
	cpy_imm_partial,
	cmp_idx_partial,
	nop_imm_partial,
	dcp_idx_partial,
	cpy_zpg_partial,
	cmp_zpg_partial,
	dec_zpg_partial,
	dcp_zpg_partial,
	iny_imp_partial,
	cmp_imm_partial,
	dex_imp_partial,
	sbx_imm_partial,
	cpy_aba_partial,
	cmp_aba_partial,
	dec_aba_partial,
	dcp_aba_partial,
	bne_rel_partial,
	cmp_idy_partial,
	kil_non_partial,
	dcp_idy_partial,
	nop_zpx_partial,
	cmp_zpx_partial,
	dec_zpx_partial,
	dcp_zpx_partial,
	cld_imp_partial,
	cmp_aby_partial,
	nop_imp_partial,
	dcp_aby_partial,
	nop_abx_partial,
	cmp_abx_partial,
	dec_abx_partial,
	dcp_abx_partial,
	cpx_imm_partial,
	sbc_idx_partial,
	nop_imm_partial,
	isb_idx_partial,
	cpx_zpg_partial,
	sbc_zpg_partial,
	inc_zpg_partial,
	isb_zpg_partial,
	inx_imp_partial,
	sbc_imm_partial,
	nop_imp_partial,
	sbc_imm_partial,
	cpx_aba_partial,
	sbc_aba_partial,
	inc_aba_partial,
	isb_aba_partial,
	beq_rel_partial,
	sbc_idy_partial,
	kil_non_partial,
	isb_idy_partial,
	nop_zpx_partial,
	sbc_zpx_partial,
	inc_zpx_partial,
	isb_zpx_partial,
	sed_imp_partial,
	sbc_aby_partial,
	nop_imp_partial,
	isb_aby_partial,
	nop_abx_partial,
	sbc_abx_partial,
	inc_abx_partial,
	isb_abx_partial,
	reset_partial
};
