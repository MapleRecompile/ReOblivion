"""Independent lossless sound pages, Rice coded in 256-word blocks.

Keep the leading byte and any unpaired tail at the front. Each block has
a stride bit, three bits of predictor order, then four bits of Rice
parameter. Bits are MSB first and each block ends with zero padding.
Predictors reference earlier original words on this page, across changes
of block parameters. Missing history at the page boundary is zero.
"""
from tools.pack.sound_delta import _words, _bytes

BLOCK = 256
COEFFICIENTS = ((), (1,), (2,-1), (3,-3,1), (4,-6,4,-1))


def _check_size(raw):
    if type(raw) is not int or not 1 <= raw <= 65536:
        raise ValueError('invalid sound page length')


def encode(data: bytes) -> bytes:
    if not isinstance(data,bytes):
        raise TypeError('expected sound bytes')
    _check_size(len(data))
    output = bytearray(data[:1])
    if not len(data)%2:
        output.append(data[-1])
    words = _words(data[1:len(data)-len(output)+1])
    best = [None]*((len(words)+BLOCK-1)//BLOCK)
    for stride in (1,2):
        residual = list(words)
        for order in range(len(COEFFICIENTS)):
            if not order and stride == 2:
                continue
            if order:
                residual = residual[:stride] + [(x-y)&65535 for x,y in zip(residual[stride:],residual)]
            for b,start in enumerate(range(0,len(words),BLOCK)):
                values = [2*x if x<32768 else 131071-2*x for x in residual[start:start+BLOCK]]
                # Estimate the parameter from the mean folded residual.
                # The ranking uses actual code lengths, including padding.
                count = len(values)
                k = max(0,(sum(values)//count).bit_length()-1)
                bits = count*(1+k)+sum(x>>k for x in values)
                size = (bits+7)//8
                if best[b] is None or size < best[b][0]:
                    best[b] = (size,(stride-1)<<7 | order<<4 | k,bits,values)
    for size,header,bits,values in best:
        output.append(header)
        k = header&15
        flag = 1<<k
        block = 0
        for value in values:
            block = (block << ((value>>k)+1+k)) | flag | (value & (flag-1))
        output.extend((block << (-bits%8)).to_bytes(size,'big'))
    return bytes(output)


def decode(data: bytes, raw: int) -> bytes:
    _check_size(raw)
    if not isinstance(data,bytes):
        raise TypeError('expected sound bytes')
    pos = 1 if raw%2 else 2
    if not pos <= len(data) <= 2*raw:
        raise ValueError('invalid Rice payload size')
    words = _words(b'')
    total = (raw-1)//2
    while len(words) < total:
        if pos>=len(data):
            raise ValueError('missing Rice header')
        header = data[pos]
        pos += 1
        stride,order,k = 1+(header>>7), (header>>4)&7, header&15
        if order>=len(COEFFICIENTS):
            raise ValueError('invalid Rice order')
        coeff = COEFFICIENTS[order]
        bits = available = 0
        for i in range(len(words), min(total,len(words)+BLOCK)):
            zeros = 0
            while not bits:
                zeros += available
                if pos>=len(data) or zeros>(65535>>k):
                    raise ValueError('missing or excessive Rice quotient')
                bits,available = data[pos],8
                pos += 1
            significant = bits.bit_length()
            zeros += available-significant
            if zeros>(65535>>k):
                raise ValueError('excessive Rice quotient')
            available = significant-1
            bits ^= 1<<available
            while available<k:
                if pos>=len(data):
                    raise ValueError('missing Rice remainder')
                bits = bits<<8 | data[pos]
                pos += 1
                available += 8
            available -= k
            value = (zeros<<k) | (bits>>available)
            bits &= (1<<available)-1
            word = (value>>1) ^ -(value&1)
            index = i-stride
            for c in coeff:
                if index<0:
                    break
                word += c*words[index]
                index -= stride
            words.append(word&65535)
        if bits:
            raise ValueError('nonzero Rice block padding')
    if pos!=len(data):
        raise ValueError('trailing Rice bytes')
    return data[:1]+_bytes(words)+(data[1:2] if not raw%2 else b'')
