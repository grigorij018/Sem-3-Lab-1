#ifndef STREAMS_H
#define STREAMS_H

#include "LazySequence.h"
#include "Exceptions.h"
#include <fstream>
#include <string>
#include <memory>

template <class T>
class IReadOnlyStream {
public:
    virtual ~IReadOnlyStream() = default;
    
    virtual bool IsEndOfStream() const = 0;
    virtual T Read() = 0;
    virtual size_t GetPosition() const = 0;
    virtual bool IsCanSeek() const = 0;
    virtual size_t Seek(size_t index) = 0;
    virtual bool IsCanGoBack() const = 0;
    virtual void Open() = 0;
    virtual void Close() = 0;
};

template <class T>
class IWriteOnlyStream {
public:
    virtual ~IWriteOnlyStream() = default;
    
    virtual size_t GetPosition() const = 0;
    virtual size_t Write(T value) = 0;
    virtual void Open() = 0;
    virtual void Close() = 0;
};

template <class T>
class SequenceReadStream : public IReadOnlyStream<T> {
private:
    std::unique_ptr<Sequence<T>> source;
    size_t current_position;
    bool is_open;

public:
    SequenceReadStream(Sequence<T>* seq) 
        : source(seq->Clone()), current_position(0), is_open(true) {}
    
    SequenceReadStream(std::unique_ptr<Sequence<T>> seq) 
        : source(std::move(seq)), current_position(0), is_open(true) {}
    
    ~SequenceReadStream() override {
        Close();
    }
    
    bool IsEndOfStream() const override {
        if (!is_open) return true;
        return current_position >= static_cast<size_t>(source->GetLength());
    }
    
    T Read() override {
        if (!is_open) throw StreamNotOpen();
        if (IsEndOfStream()) throw EndOfStream();
        
        T value = source->Get(current_position);
        current_position++;
        return value;
    }
    
    size_t GetPosition() const override {
        return current_position;
    }
    
    bool IsCanSeek() const override {
        return true;
    }
    
    size_t Seek(size_t index) override {
        if (index >= static_cast<size_t>(source->GetLength())) {
            throw IndexOutOfRange();
        }
        current_position = index;
        return current_position;
    }
    
    bool IsCanGoBack() const override {
        return current_position > 0;
    }
    
    void Open() override {
        is_open = true;
    }
    
    void Close() override {
        is_open = false;
    }
};

template <class T>
class LazySequenceReadStream : public IReadOnlyStream<T> {
private:
    std::unique_ptr<LazySequence<T>> lazy_source;
    size_t current_position;
    bool is_open;

public:
    LazySequenceReadStream(LazySequence<T>* lazy_seq)
        : lazy_source(std::make_unique<LazySequence<T>>(*lazy_seq)), 
          current_position(0), is_open(true) {}
    
    LazySequenceReadStream(std::unique_ptr<LazySequence<T>> lazy_seq)
        : lazy_source(std::move(lazy_seq)), current_position(0), is_open(true) {}
    
    ~LazySequenceReadStream() override {
        Close();
    }
    
    bool IsEndOfStream() const override {
        if (!is_open) return true;
        
        try {
            return current_position >= static_cast<size_t>(lazy_source->GetLength());
        } catch (const std::runtime_error&) {
            return false;
        }
    }
    
    T Read() override {
        if (!is_open) throw StreamNotOpen();
        if (IsEndOfStream()) throw EndOfStream();
        
        T value = lazy_source->Get(current_position);
        current_position++;
        return value;
    }
    
    size_t GetPosition() const override {
        return current_position;
    }
    
    bool IsCanSeek() const override {
        return true;
    }
    
    size_t Seek(size_t index) override {
        try {
            if (index >= static_cast<size_t>(lazy_source->GetLength())) {
                throw IndexOutOfRange();
            }
        } catch (const std::runtime_error&) {
        }
        
        current_position = index;
        return current_position;
    }
    
    bool IsCanGoBack() const override {
        return current_position > 0;
    }
    
    void Open() override {
        is_open = true;
    }
    
    void Close() override {
        is_open = false;
    }
};

template <class T>
class FileReadStream : public IReadOnlyStream<T> {
private:
    std::unique_ptr<std::ifstream> file_stream;
    std::string filename;
    size_t current_position;
    bool is_open;

public:
    FileReadStream(const std::string& filename) 
        : filename(filename), current_position(0), is_open(false) {
        file_stream = std::make_unique<std::ifstream>(filename, std::ios::binary);
        if (!file_stream->is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
        is_open = true;
    }
    
    ~FileReadStream() override {
        Close();
    }
    
    bool IsEndOfStream() const override {
        if (!is_open) return true;
        return file_stream->eof();
    }
    
    T Read() override {
        if (!is_open) throw StreamNotOpen();
        if (IsEndOfStream()) throw EndOfStream();
        
        T value;
        file_stream->read(reinterpret_cast<char*>(&value), sizeof(T));
        if (file_stream->fail()) {
            throw EndOfStream();
        }
        
        current_position++;
        return value;
    }
    
    size_t GetPosition() const override {
        return current_position;
    }
    
    bool IsCanSeek() const override {
        return true;
    }
    
    size_t Seek(size_t index) override {
        file_stream->seekg(index * sizeof(T));
        if (file_stream->fail()) {
            throw IndexOutOfRange();
        }
        
        current_position = index;
        return current_position;
    }
    
    bool IsCanGoBack() const override {
        return current_position > 0;
    }
    
    void Open() override {
        if (is_open) return;
        
        file_stream = std::make_unique<std::ifstream>(filename, std::ios::binary);
        if (!file_stream->is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
        is_open = true;
    }
    
    void Close() override {
        if (!is_open) return;
        
        if (file_stream) {
            file_stream->close();
        }
        is_open = false;
    }
};

template <class T>
class SequenceWriteStream : public IWriteOnlyStream<T> {
private:
    std::unique_ptr<Sequence<T>> destination;
    size_t current_position;
    bool is_open;

public:
    SequenceWriteStream(Sequence<T>* seq)
        : destination(seq->Clone()), current_position(0), is_open(true) {}
    
    SequenceWriteStream(std::unique_ptr<Sequence<T>> seq)
        : destination(std::move(seq)), current_position(0), is_open(true) {}
    
    ~SequenceWriteStream() override {
        Close();
    }
    
    size_t GetPosition() const override {
        return current_position;
    }
    
    size_t Write(T value) override {
        if (!is_open) throw StreamNotOpen();
        
        destination->Append(value);
        current_position++;
        return current_position;
    }
    
    void Open() override {
        is_open = true;
    }
    
    void Close() override {
        is_open = false;
    }
};

template <class T>
class FileWriteStream : public IWriteOnlyStream<T> {
private:
    std::unique_ptr<std::ofstream> file_stream;
    std::string filename;
    size_t current_position;
    bool is_open;

public:
    FileWriteStream(const std::string& filename)
        : filename(filename), current_position(0), is_open(false) {
        file_stream = std::make_unique<std::ofstream>(filename, std::ios::binary);
        if (!file_stream->is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
        is_open = true;
    }
    
    ~FileWriteStream() override {
        Close();
    }
    
    size_t GetPosition() const override {
        return current_position;
    }
    
    size_t Write(T value) override {
        if (!is_open) throw StreamNotOpen();
        
        file_stream->write(reinterpret_cast<const char*>(&value), sizeof(T));
        if (file_stream->fail()) {
            throw std::runtime_error("Write failed");
        }
        
        current_position++;
        return current_position;
    }
    
    void Open() override {
        if (is_open) return;
        
        file_stream = std::make_unique<std::ofstream>(filename, std::ios::binary);
        if (!file_stream->is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
        is_open = true;
    }
    
    void Close() override {
        if (!is_open) return;
        
        if (file_stream) {
            file_stream->close();
        }
        is_open = false;
    }
};

template <class T>
class ReadOnlyStream {
private:
    std::unique_ptr<IReadOnlyStream<T>> impl;

public:
    ReadOnlyStream(Sequence<T>* seq) 
        : impl(std::make_unique<SequenceReadStream<T>>(seq)) {}
    
    ReadOnlyStream(LazySequence<T>* lazy_seq)
        : impl(std::make_unique<LazySequenceReadStream<T>>(lazy_seq)) {}
    
    ReadOnlyStream(const std::string& filename) 
        : impl(std::make_unique<FileReadStream<T>>(filename)) {}
    
    bool IsEndOfStream() const { return impl->IsEndOfStream(); }
    T Read() { return impl->Read(); }
    size_t GetPosition() const { return impl->GetPosition(); }
    bool IsCanSeek() const { return impl->IsCanSeek(); }
    size_t Seek(size_t index) { return impl->Seek(index); }
    bool IsCanGoBack() const { return impl->IsCanGoBack(); }
    void Open() { impl->Open(); }
    void Close() { impl->Close(); }
};

template <class T>
class WriteOnlyStream {
private:
    std::unique_ptr<IWriteOnlyStream<T>> impl;

public:
    WriteOnlyStream(Sequence<T>* seq)
        : impl(std::make_unique<SequenceWriteStream<T>>(seq)) {}
    
    WriteOnlyStream(const std::string& filename)
        : impl(std::make_unique<FileWriteStream<T>>(filename)) {}
    
    size_t GetPosition() const { return impl->GetPosition(); }
    size_t Write(T value) { return impl->Write(value); }
    void Open() { impl->Open(); }
    void Close() { impl->Close(); }
};

#endif