#pragma once

namespace pt {
  namespace generators {
    namespace std {
      class distribution {
      public:
        virtual ~distribution() {}
        virtual unsigned int operator()() = 0;
        virtual unsigned int operator()(unsigned int steps) = 0;
      };
    }
  }
}
