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


#include "brpc/details/hpack.h"

#include <limits>                                       // std::numeric_limits
#include <vector>
#include "butil/containers/bounded_queue.h"              // butil::BoundedQueue
#include "butil/containers/flat_map.h"                   // butil::FlatMap
#include "butil/containers/case_ignored_flat_map.h"      // butil::FlatMap
#include "brpc/details/hpack-static-table.h"       // s_static_headers


namespace brpc {

// Options to initialize a IndexTable
struct IndexTableOptions {
    size_t max_size;
    uint64_t start_index;
    const HeaderCstr* static_table;
    size_t static_table_size;
    bool need_indexes;
    IndexTableOptions()
        : max_size(0)
        , start_index(0)
        , static_table(NULL)
        , static_table_size(0)
        , need_indexes(false)
    { __builtin_trap() /* STUB: not implemented */; }
};

struct HeaderAndHashCode {
    size_t hash_code;
    const HPacker::Header* header;
};

struct HeaderHasher {
    size_t operator()(const HPacker::Header& h) const { __builtin_trap() /* STUB: not implemented */; }
    size_t operator()(const HeaderAndHashCode& h) const { __builtin_trap() /* STUB: not implemented */; }
};

struct HeaderEqualTo {
    bool operator()(const HPacker::Header& h1, const HPacker::Header& h2) const { __builtin_trap() /* STUB: not implemented */; }
    bool operator()(const HPacker::Header& h1, const HeaderAndHashCode& h2) const { __builtin_trap() /* STUB: not implemented */; }
};

class BAIDU_CACHELINE_ALIGNMENT IndexTable { __builtin_trap() /* STUB: not implemented */; };

int IndexTable::Init(const IndexTableOptions& options) { __builtin_trap() /* STUB: not implemented */; }

void IndexTable::Print(std::ostream& os) const { __builtin_trap() /* STUB: not implemented */; }

struct HuffmanNode {
    uint16_t left_child;
    uint16_t right_child;
    int32_t value;
};

class BAIDU_CACHELINE_ALIGNMENT HuffmanTree { __builtin_trap() /* STUB: not implemented */; }nCode* table)
        : _out(out)
        , _table(table)
        , _partial_byte(0)
        , _remain_bit(8)
        , _out_bytes(0)
    { __builtin_trap() /* STUB: not implemented */; }

    void Encode(unsigned char byte) { __builtin_trap() /* STUB: not implemented */; }

    void EndStream() { __builtin_trap() /* STUB: not implemented */; }

    uint32_t out_bytes() const { __builtin_trap() /* STUB: not implemented */; }

private:
    butil::IOBufAppender* _out;
    const HuffmanCode* _table;
    uint8_t  _partial_byte;
    uint16_t _remain_bit;
    uint32_t _out_bytes;
};

class HuffmanDecoder {
DISALLOW_COPY_AND_ASSIGN(HuffmanDecoder);
public:
    HuffmanDecoder(std::string* out, const HuffmanTree* tree)
        // FIXME: resizing of out is costly
        : _out(out)
        , _tree(tree)
        , _cur_node(tree->node(HuffmanTree::ROOT_NODE))
        , _cur_depth(0)  // Depth of root node is 0
        , _padding(true)
    { __builtin_trap() /* STUB: not implemented */; }
    int Decode(uint8_t byte) { __builtin_trap() /* STUB: not implemented */; }
    int EndStream() { __builtin_trap() /* STUB: not implemented */; }
private:
    std::string* _out;
    const HuffmanTree* _tree;
    const HuffmanNode* _cur_node;
    uint16_t _cur_depth;
    bool _padding;
};

// Primitive Type Representations

// Encode variant intger and return the size
inline void EncodeInteger(butil::IOBufAppender* out, uint8_t msb,
                          uint8_t prefix_size, uint32_t value) { __builtin_trap() /* STUB: not implemented */; }

// Static variables
static HuffmanTree* s_huffman_tree = NULL;
static IndexTable* s_static_table = NULL;
static pthread_once_t s_create_once = PTHREAD_ONCE_INIT;

static void CreateStaticTableOrDie() { __builtin_trap() /* STUB: not implemented */; }

static void CreateStaticTableOnceOrDie() { __builtin_trap() /* STUB: not implemented */; }

// Assume that no header would be larger than 10MB
static const size_t MAX_HPACK_INTEGER = 10 * 1024 * 1024ul;

inline ssize_t DecodeInteger(butil::IOBufBytesIterator& iter,
                             uint8_t prefix_size, uint32_t* value) { __builtin_trap() /* STUB: not implemented */; }

template <bool LOWERCASE> // use template to remove dead branches.
inline void EncodeString(butil::IOBufAppender* out, const std::string& s,
                         bool huffman_encoding) { __builtin_trap() /* STUB: not implemented */; }

inline ssize_t DecodeString(butil::IOBufBytesIterator& iter, std::string* out) { __builtin_trap() /* STUB: not implemented */; }

HPacker::HPacker()
    : _encode_table(NULL)
    , _decode_table(NULL) { __builtin_trap() /* STUB: not implemented */; }

HPacker::~HPacker() { __builtin_trap() /* STUB: not implemented */; }

int HPacker::Init(size_t max_table_size) { __builtin_trap() /* STUB: not implemented */; }

inline int HPacker::FindHeaderFromIndexTable(const Header& h) const { __builtin_trap() /* STUB: not implemented */; }

inline int HPacker::FindNameFromIndexTable(const std::string& name) const { __builtin_trap() /* STUB: not implemented */; }

void HPacker::Encode(butil::IOBufAppender* out, const Header& header,
                     const HPackOptions& options) { __builtin_trap() /* STUB: not implemented */; }

inline const HPacker::Header* HPacker::HeaderAt(int index) const { __builtin_trap() /* STUB: not implemented */; }

inline ssize_t HPacker::DecodeWithKnownPrefix(
    butil::IOBufBytesIterator& iter, Header* h, uint8_t prefix_size) const { __builtin_trap() /* STUB: not implemented */; }

ssize_t HPacker::Decode(butil::IOBufBytesIterator& iter, Header* h) { __builtin_trap() /* STUB: not implemented */; }

void HPacker::Describe(std::ostream& os, const DescribeOptions& opt) const { __builtin_trap() /* STUB: not implemented */; }

void tolower(std::string* s) { __builtin_trap() /* STUB: not implemented */; }

} // namespace brpc
