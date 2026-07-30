// Licensed to the Apache Software Foundation (ASF) under one
// or more contributor license agreements.  See the NOTICE file
// distributed with this work for additional information
// regarding copyright ownership.  The ASF licenses this file
// to you under the Apache License, Version 2.0 (the
// "License"); you may not use this file except in compliance
// with the License.  You may obtain a copy of the License at
//
//   http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing,
// software distributed under the License is distributed on an
// "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
// KIND, either express or implied.  See the License for the
// specific language governing permissions and limitations
// under the License.


// [Modified from the code in SRS2 (src/kernel/srs_kernel_ts.cpp)]
// The MIT License (MIT)
// Copyright (c) 2013-2015 SRS(ossrs)
// Permission is hereby granted, free of charge, to any person obtaining a copy of
// this software and associated documentation files (the "Software"), to deal in
// the Software without restriction, including without limitation the rights to
// use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
// the Software, and to permit persons to whom the Software is furnished to do so,
// subject to the following conditions:
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
// FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
// COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
// IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
// CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

#include "brpc/log.h"
#include "brpc/policy/rtmp_protocol.h"
#include "brpc/ts.h"


namespace brpc {

/*-
 * Copyright (c) 2008 Joerg Sonnenberger
 * Copyright (c) 2009-2012 Michihiro NAKAJIMA
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR(S) ``AS IS'' AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR(S) BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */
static const uint32_t crctab[] = {
	0x0,
	0x04c11db7, 0x09823b6e, 0x0d4326d9, 0x130476dc, 0x17c56b6b,
	0x1a864db2, 0x1e475005, 0x2608edb8, 0x22c9f00f, 0x2f8ad6d6,
	0x2b4bcb61, 0x350c9b64, 0x31cd86d3, 0x3c8ea00a, 0x384fbdbd,
	0x4c11db70, 0x48d0c6c7, 0x4593e01e, 0x4152fda9, 0x5f15adac,
	0x5bd4b01b, 0x569796c2, 0x52568b75, 0x6a1936c8, 0x6ed82b7f,
	0x639b0da6, 0x675a1011, 0x791d4014, 0x7ddc5da3, 0x709f7b7a,
	0x745e66cd, 0x9823b6e0, 0x9ce2ab57, 0x91a18d8e, 0x95609039,
	0x8b27c03c, 0x8fe6dd8b, 0x82a5fb52, 0x8664e6e5, 0xbe2b5b58,
	0xbaea46ef, 0xb7a96036, 0xb3687d81, 0xad2f2d84, 0xa9ee3033,
	0xa4ad16ea, 0xa06c0b5d, 0xd4326d90, 0xd0f37027, 0xddb056fe,
	0xd9714b49, 0xc7361b4c, 0xc3f706fb, 0xceb42022, 0xca753d95,
	0xf23a8028, 0xf6fb9d9f, 0xfbb8bb46, 0xff79a6f1, 0xe13ef6f4,
	0xe5ffeb43, 0xe8bccd9a, 0xec7dd02d, 0x34867077, 0x30476dc0,
	0x3d044b19, 0x39c556ae, 0x278206ab, 0x23431b1c, 0x2e003dc5,
	0x2ac12072, 0x128e9dcf, 0x164f8078, 0x1b0ca6a1, 0x1fcdbb16,
	0x018aeb13, 0x054bf6a4, 0x0808d07d, 0x0cc9cdca, 0x7897ab07,
	0x7c56b6b0, 0x71159069, 0x75d48dde, 0x6b93dddb, 0x6f52c06c,
	0x6211e6b5, 0x66d0fb02, 0x5e9f46bf, 0x5a5e5b08, 0x571d7dd1,
	0x53dc6066, 0x4d9b3063, 0x495a2dd4, 0x44190b0d, 0x40d816ba,
	0xaca5c697, 0xa864db20, 0xa527fdf9, 0xa1e6e04e, 0xbfa1b04b,
	0xbb60adfc, 0xb6238b25, 0xb2e29692, 0x8aad2b2f, 0x8e6c3698,
	0x832f1041, 0x87ee0df6, 0x99a95df3, 0x9d684044, 0x902b669d,
	0x94ea7b2a, 0xe0b41de7, 0xe4750050, 0xe9362689, 0xedf73b3e,
	0xf3b06b3b, 0xf771768c, 0xfa325055, 0xfef34de2, 0xc6bcf05f,
	0xc27dede8, 0xcf3ecb31, 0xcbffd686, 0xd5b88683, 0xd1799b34,
	0xdc3abded, 0xd8fba05a, 0x690ce0ee, 0x6dcdfd59, 0x608edb80,
	0x644fc637, 0x7a089632, 0x7ec98b85, 0x738aad5c, 0x774bb0eb,
	0x4f040d56, 0x4bc510e1, 0x46863638, 0x42472b8f, 0x5c007b8a,
	0x58c1663d, 0x558240e4, 0x51435d53, 0x251d3b9e, 0x21dc2629,
	0x2c9f00f0, 0x285e1d47, 0x36194d42, 0x32d850f5, 0x3f9b762c,
	0x3b5a6b9b, 0x0315d626, 0x07d4cb91, 0x0a97ed48, 0x0e56f0ff,
	0x1011a0fa, 0x14d0bd4d, 0x19939b94, 0x1d528623, 0xf12f560e,
	0xf5ee4bb9, 0xf8ad6d60, 0xfc6c70d7, 0xe22b20d2, 0xe6ea3d65,
	0xeba91bbc, 0xef68060b, 0xd727bbb6, 0xd3e6a601, 0xdea580d8,
	0xda649d6f, 0xc423cd6a, 0xc0e2d0dd, 0xcda1f604, 0xc960ebb3,
	0xbd3e8d7e, 0xb9ff90c9, 0xb4bcb610, 0xb07daba7, 0xae3afba2,
	0xaafbe615, 0xa7b8c0cc, 0xa379dd7b, 0x9b3660c6, 0x9ff77d71,
	0x92b45ba8, 0x9675461f, 0x8832161a, 0x8cf30bad, 0x81b02d74,
	0x857130c3, 0x5d8a9099, 0x594b8d2e, 0x5408abf7, 0x50c9b640,
	0x4e8ee645, 0x4a4ffbf2, 0x470cdd2b, 0x43cdc09c, 0x7b827d21,
	0x7f436096, 0x7200464f, 0x76c15bf8, 0x68860bfd, 0x6c47164a,
	0x61043093, 0x65c52d24, 0x119b4be9, 0x155a565e, 0x18197087,
	0x1cd86d30, 0x029f3d35, 0x065e2082, 0x0b1d065b, 0x0fdc1bec,
	0x3793a651, 0x3352bbe6, 0x3e119d3f, 0x3ad08088, 0x2497d08d,
	0x2056cd3a, 0x2d15ebe3, 0x29d4f654, 0xc5a92679, 0xc1683bce,
	0xcc2b1d17, 0xc8ea00a0, 0xd6ad50a5, 0xd26c4d12, 0xdf2f6bcb,
	0xdbee767c, 0xe3a1cbc1, 0xe760d676, 0xea23f0af, 0xeee2ed18,
	0xf0a5bd1d, 0xf464a0aa, 0xf9278673, 0xfde69bc4, 0x89b8fd09,
	0x8d79e0be, 0x803ac667, 0x84fbdbd0, 0x9abc8bd5, 0x9e7d9662,
	0x933eb0bb, 0x97ffad0c, 0xafb010b1, 0xab710d06, 0xa6322bdf,
	0xa2f33668, 0xbcb4666d, 0xb8757bda, 0xb5365d03, 0xb1f740b4
};

uint32_t crc32_ts(const void* data, size_t len) { __builtin_trap() /* STUB: not implemented */; }

// Transport Stream packets are 188 bytes in length.
static const size_t TS_PACKET_SIZE = 188;

static const int TS_PMT_NUMBER = 1;

// Table 2-3 - PID table, hls-mpeg-ts-iso13818-1.pdf, page 37
// NOTE - The transport packets with PID values 0x0000, 0x0001, and
// 0x0010-0x1FFE are allowed to carry a PCR.
// Program Association Table(see Table 2-25)
static const TsPid TS_PID_PAT = (TsPid)0x00;
// Conditional Access Table (see Table 2-27)
//static const TsPid TS_PID_CAT = (TsPid)0x01;
// Transport Stream Description Table
//static const TsPid TS_PID_TSDT = (TsPid)0x02;
//static const TsPid TS_PID_RESERVED_START = (TsPid)0x03;
// static const TsPid TS_PID_RESERVED_END = (TsPid)0x0f;
// May be assigned as network_PID; Program_map_PID; elementary_PID; or for
// other purposes
//static const TsPid TS_PID_APP_START = (TsPid)0x10;
static const TsPid TS_PID_VIDEO_AVC = (TsPid)0x100;
static const TsPid TS_PID_AUDIO_AAC = (TsPid)0x101;
static const TsPid TS_PID_AUDIO_MP3 = (TsPid)0x102;
static const TsPid TS_PID_PMT = (TsPid)0x1001;
//static const TsPid TS_PID_APP_END = (TsPid)0x1ffe;
static const TsPid TS_PID_NULL = (TsPid)0x01FFF;// null packets (see Table 2-3)

// The sync_byte is a fixed 8-bit field whose value is '0100 0111' (0x47).
// Sync_byte emulation in the choice of values for other regularly
// occurring fields, such as PID, should be avoided.
static const int8_t TS_SYNC_BYTE = 0x47; // 8 bits

const char* TsStream2Str(TsStream stream) { __builtin_trap() /* STUB: not implemented */; }

// the media audio/video message parsed from PES packet.
struct TsWriter::TsMessage {
public:
    TsMessage()
        : write_pcr(false)
        , is_discontinuity(false)
        , dts(0)
        , pts(0)
        , sid(TS_PES_STREAM_ID_UNKNOWN)
        , PES_packet_length(0)
        , continuity_counter(0) { __builtin_trap() /* STUB: not implemented */; }

    // whether this message with pcr(program_clock_reference)
    // generally, the video IDR(keyframe) carries the pcr info.
    bool write_pcr;
    
    // whether got discontinuity ts, for example, sequence header changed.
    // TODO: always false right now.
    bool is_discontinuity;
    
    // the timestamp in 90khz
    int64_t dts;
    int64_t pts;
    
    // the id of pes stream to indicate the payload codec.
    TsPESStreamId sid;
    
    // size of payload, 0 indicates the length() of payload.
    uint16_t PES_packet_length;
    
    uint8_t continuity_counter;
    
    butil::IOBuf payload;
};

// whether the sid indicates the elementary stream audio.
inline bool is_audio(TsPESStreamId sid) { __builtin_trap() /* STUB: not implemented */; }

// whether the sid indicates the elementary stream video.
inline bool is_video(TsPESStreamId sid) { __builtin_trap() /* STUB: not implemented */; }

TsChannelGroup::TsChannelGroup() { __builtin_trap() /* STUB: not implemented */; }
TsChannelGroup::~TsChannelGroup() { __builtin_trap() /* STUB: not implemented */; }

TsChannel* TsChannelGroup::get(TsPid pid) { __builtin_trap() /* STUB: not implemented */; }

TsChannel* TsChannelGroup::set(TsPid pid) { __builtin_trap() /* STUB: not implemented */; }

TsPacket::TsPacket(TsChannelGroup* g)
    : _modified(false)
    , _transport_error_indicator(0)
    , _payload_unit_start_indicator(0)
    , _transport_priority(0)
    , _pid(TS_PID_PAT)
    , _transport_scrambling_control(TS_SCRAMBLED_DISABLED)
    , _adaptation_field_control(TS_AF_RESERVED)
    , _continuity_counter(0)
    , _adaptation_field(NULL)
    , _payload(NULL)
    , _tschan_group(g) { __builtin_trap() /* STUB: not implemented */; }

TsPacket::~TsPacket() { __builtin_trap() /* STUB: not implemented */; }

void TsPacket::Reset() { __builtin_trap() /* STUB: not implemented */; }

TsAdaptationField* TsPacket::CreateAdaptationField() { __builtin_trap() /* STUB: not implemented */; }

size_t TsPacket::ByteSize() const { __builtin_trap() /* STUB: not implemented */; }

int TsPacket::Encode(void* data) const { __builtin_trap() /* STUB: not implemented */; }

void TsPacket::AddPadding(size_t num_stuffings) { __builtin_trap() /* STUB: not implemented */; }

void TsPacket::CreateAsPAT(int16_t pmt_number, TsPid pmt_pid) { __builtin_trap() /* STUB: not implemented */; }

int TsPacket::CreateAsPMT(int16_t pmt_number, TsPid pmt_pid,
                         TsPid vpid, TsStream vs,
                         TsPid apid, TsStream as) { __builtin_trap() /* STUB: not implemented */; }

void TsPacket::CreateAsPESFirst(TsPid pid, TsPESStreamId sid,
                                uint8_t continuity_counter, bool discontinuity, 
                                int64_t pcr, int64_t dts, int64_t pts, int size) { __builtin_trap() /* STUB: not implemented */; }

void TsPacket::CreateAsPESContinue(TsPid pid, uint8_t continuity_counter) { __builtin_trap() /* STUB: not implemented */; }

TsAdaptationField::TsAdaptationField()
    : discontinuity_indicator(0)
    , random_access_indicator(0)
    , elementary_stream_priority_indicator(0)
    , PCR_flag(0)
    , OPCR_flag(0)
    , splicing_point_flag(0)
    , transport_private_data_flag(0)
    , adaptation_field_extension_flag(0)
    , program_clock_reference_base(0)
    , program_clock_reference_extension(0)
    , original_program_clock_reference_base(0)
    , original_program_clock_reference_extension(0)
    , splice_countdown(0)
    , transport_private_data_length(0)
    , transport_private_data(NULL)
    , adaptation_field_extension_length(0)
    , ltw_flag(0)
    , piecewise_rate_flag(0)
    , seamless_splice_flag(0)
    , ltw_valid_flag(0)
    , ltw_offset(0)
    , piecewise_rate(0)
    , splice_type(0)
    , DTS_next_AU0(0)
    , marker_bit0(0)
    , DTS_next_AU1(0)
    , marker_bit1(0)
    , DTS_next_AU2(0)
    , marker_bit2(0)
    , nb_af_ext_reserved(0)
    , nb_af_reserved(0) { __builtin_trap() /* STUB: not implemented */; }

TsAdaptationField::~TsAdaptationField() { __builtin_trap() /* STUB: not implemented */; }

size_t TsAdaptationField::ByteSize() const { __builtin_trap() /* STUB: not implemented */; }

int TsAdaptationField::Encode(
    void* data, TsAdaptationFieldType adaptation_field_control) const { __builtin_trap() /* STUB: not implemented */; }

TsPayload::TsPayload(const TsPacket* p) : _packet(p) { __builtin_trap() /* STUB: not implemented */; }
TsPayload::~TsPayload() { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPES::TsPayloadPES(const TsPacket* p) : TsPayload(p) { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPES::~TsPayloadPES() { __builtin_trap() /* STUB: not implemented */; }

size_t TsPayloadPES::ByteSize() const { __builtin_trap() /* STUB: not implemented */; }

int TsPayloadPES::Encode(void* data) const { __builtin_trap() /* STUB: not implemented */; }

void TsPayloadPES::encode_33bits_dts_pts(
    char** data, uint8_t fb, int64_t v) const { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPSI::TsPayloadPSI(const TsPacket* p)
    : TsPayload(p)
    , _section_length(-1)
    , pointer_field(0)
    , section_syntax_indicator(1)
    , table_id(TS_PSI_ID_PAS) { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPSI::~TsPayloadPSI() { __builtin_trap() /* STUB: not implemented */; }

size_t TsPayloadPSI::ByteSize() const { __builtin_trap() /* STUB: not implemented */; }

int TsPayloadPSI::Encode(void* data) const { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPATProgram::TsPayloadPATProgram(int16_t number, TsPid pid2)
    : program_number(number)
    , pid(pid2) { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPATProgram::~TsPayloadPATProgram() { __builtin_trap() /* STUB: not implemented */; }

int TsPayloadPATProgram::Encode(void* data) const { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPAT::TsPayloadPAT(const TsPacket* p)
    : TsPayloadPSI(p)
    , transport_stream_id(0)
    , version_number(0)
    , current_next_indicator(0)
    , section_number(0)
    , last_section_number(0) { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPAT::~TsPayloadPAT() { __builtin_trap() /* STUB: not implemented */; }

size_t TsPayloadPAT::PsiByteSize() const { __builtin_trap() /* STUB: not implemented */; }

int TsPayloadPAT::PsiEncode(void* data) const { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPMTESInfo::TsPayloadPMTESInfo(TsStream st, TsPid epid)
    : stream_type(st)
    , elementary_PID(epid)
    , ES_info_length(0)
    , ES_info(NULL) { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPMTESInfo::~TsPayloadPMTESInfo() { __builtin_trap() /* STUB: not implemented */; }

size_t TsPayloadPMTESInfo::ByteSize() const { __builtin_trap() /* STUB: not implemented */; }

int TsPayloadPMTESInfo::Encode(void* data) const { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPMT::TsPayloadPMT(const TsPacket* p)
    : TsPayloadPSI(p)
    , program_info_length(0)
    , program_info_desc(NULL) { __builtin_trap() /* STUB: not implemented */; }

TsPayloadPMT::~TsPayloadPMT() { __builtin_trap() /* STUB: not implemented */; }

size_t TsPayloadPMT::PsiByteSize() const { __builtin_trap() /* STUB: not implemented */; }

int TsPayloadPMT::PsiEncode(void* data) const { __builtin_trap() /* STUB: not implemented */; }

TsStream FlvVideoCodec2TsStream(FlvVideoCodec codec, TsPid* pid) { __builtin_trap() /* STUB: not implemented */; }

TsStream FlvAudioCodec2TsStream(FlvAudioCodec codec, TsPid* pid) { __builtin_trap() /* STUB: not implemented */; }

AACProfile AACObjectType2Profile(AACObjectType object_type) { __builtin_trap() /* STUB: not implemented */; }

TsWriter::TsWriter(butil::IOBuf* outbuf)
    : _outbuf(outbuf)
    , _nalu_format(AVC_NALU_FORMAT_UNKNOWN)
    , _has_avc_seq_header(false)
    , _has_aac_seq_header(false)
    , _encoded_pat_pmt(false)
    , _last_video_stream(TS_STREAM_VIDEO_H264)
    , _last_video_pid(TS_PID_VIDEO_AVC)
    , _last_audio_stream(TS_STREAM_AUDIO_AAC)
    , _last_audio_pid(TS_PID_AUDIO_AAC)
    , _discontinuity_counter(0) { __builtin_trap() /* STUB: not implemented */; }

TsWriter::~TsWriter() { __builtin_trap() /* STUB: not implemented */; }

butil::Status TsWriter::Write(const RtmpAudioMessage& msg) { __builtin_trap() /* STUB: not implemented */; }

// mux the samples in annexb format,
// H.264-AVC-ISO_IEC_14496-10-2012.pdf, page 324.
// 00 00 00 01 // header
//     xxxxxxx // data bytes
// 00 00 01    // continue header
//     xxxxxxx // data bytes.
//
// nal_unit_type specifies the type of RBSP data structure contained in
// the NAL unit as specified in Table 7-1.
// Table 7-1 - NAL unit type codes, syntax element categories, and NAL
// unit type classes. H.264-AVC-ISO_IEC_14496-10-2012.pdf, page 83.
//      1, Coded slice of a non-IDR picture slice_layer_without_partitioning_rbsp( )
//      2, Coded slice data partition A slice_data_partition_a_layer_rbsp( )
//      3, Coded slice data partition B slice_data_partition_b_layer_rbsp( )
//      4, Coded slice data partition C slice_data_partition_c_layer_rbsp( )
//      5, Coded slice of an IDR picture slice_layer_without_partitioning_rbsp( )
//      6, Supplemental enhancement information (SEI) sei_rbsp( )
//      7, Sequence parameter set seq_parameter_set_rbsp( )
//      8, Picture parameter set pic_parameter_set_rbsp( )
//      9, Access unit delimiter access_unit_delimiter_rbsp( )
//      10, End of sequence end_of_seq_rbsp( )
//      11, End of stream end_of_stream_rbsp( )
//      12, Filler data filler_data_rbsp( )
//      13, Sequence parameter set extension seq_parameter_set_extension_rbsp( )
//      14, Prefix NAL unit prefix_nal_unit_rbsp( )
//      15, Subset sequence parameter set subset_seq_parameter_set_rbsp( )
//      19, Coded slice of an auxiliary coded picture without partitioning slice_layer_without_partitioning_rbsp( )
//      20, Coded slice extension slice_layer_extension_rbsp( )
// the first ts message of apple sample:
//      annexb 4B header, 2B aud(nal_unit_type:6)(0x09 0xf0)
//      annexb 4B header, 19B sps(nal_unit_type:7)
//      annexb 3B header, 4B pps(nal_unit_type:8)
//      annexb 3B header, 12B nalu(nal_unit_type:6)
//      annexb 3B header, 21B nalu(nal_unit_type:6)
//      annexb 3B header, 2762B nalu(nal_unit_type:5)
//      annexb 3B header, 3535B nalu(nal_unit_type:5)
// the second ts message of apple ts sample:
//      annexb 4B header, 2B aud(nal_unit_type:6)(0x09 0xf0)
//      annexb 3B header, 21B nalu(nal_unit_type:6)
//      annexb 3B header, 379B nalu(nal_unit_type:1)
//      annexb 3B header, 406B nalu(nal_unit_type:1)
static const uint8_t fresh_nalu_header[] = { 0x00, 0x00, 0x00, 0x01 };
static const uint8_t cont_nalu_header[] = { 0x00, 0x00, 0x01 };
    
// the aud(access unit delimiter) before each frame.
// 7.3.2.4 Access unit delimiter RBSP syntax
// H.264-AVC-ISO_IEC_14496-10-2012.pdf, page 66.
// primary_pic_type u(3), the first 3bits, primary_pic_type indicates
// that the slice_type values for all slices of the primary coded picture
// are members of the set listed in Table 7-5 for the given value of
// primary_pic_type.
//      0, slice_type 2, 7
//      1, slice_type 0, 2, 5, 7
//      2, slice_type 0, 1, 2, 5, 6, 7
//      3, slice_type 4, 9
//      4, slice_type 3, 4, 8, 9
//      5, slice_type 2, 4, 7, 9
//      6, slice_type 0, 2, 3, 4, 5, 7, 8, 9
//      7, slice_type 0, 1, 2, 3, 4, 5, 6, 7, 8, 9
// 7.4.2.4 Access unit delimiter RBSP semantics
// H.264-AVC-ISO_IEC_14496-10-2012.pdf, page 102.
//
// slice_type specifies the coding type of the slice according to Table 7-6.
//      0, P (P slice)
//      1, B (B slice)
//      2, I (I slice)
//      3, SP (SP slice)
//      4, SI (SI slice)
//      5, P (P slice)
//      6, B (B slice)
//      7, I (I slice)
//      8, SP (SP slice)
//      9, SI (SI slice)
// H.264-AVC-ISO_IEC_14496-10-2012.pdf, page 105.
//static const uint8_t aud_nalu_7[] = { 0x09, 0xf0};
static const uint8_t fresh_nalu_header_and_aud_nalu_7[] =
{ 0x00, 0x00, 0x00, 0x01, 0x09, 0xf0};

butil::Status TsWriter::Write(const RtmpVideoMessage& msg) { __builtin_trap() /* STUB: not implemented */; }

butil::Status
TsWriter::EncodePATPMT(TsStream vs, TsPid vpid, TsStream as, TsPid apid) { __builtin_trap() /* STUB: not implemented */; }

butil::Status TsWriter::Encode(TsMessage* msg, TsStream stream, TsPid pid) { __builtin_trap() /* STUB: not implemented */; }

butil::Status TsWriter::EncodePES(TsMessage* msg, TsStream sid, TsPid pid,
                                 bool pure_audio) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
