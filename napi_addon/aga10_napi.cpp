#include <napi.h>
#include "aga10.h"

// Helper function to convert a Napi::Object to an AGA10STRUCT
void ObjectToAGA10STRUCT(Napi::Object obj, AGA10STRUCT* s) {
    s->lStatus = obj.Get("lStatus").As<Napi::Number>().Int32Value();
    s->bForceUpdate = obj.Get("bForceUpdate").As<Napi::Boolean>().Value();
    s->dPb = obj.Get("dPb").As<Napi::Number>().DoubleValue();
    s->dTb = obj.Get("dTb").As<Napi::Number>().DoubleValue();
    s->dPf = obj.Get("dPf").As<Napi::Number>().DoubleValue();
    s->dTf = obj.Get("dTf").As<Napi::Number>().DoubleValue();

    Napi::Array mixture = obj.Get("adMixture").As<Napi::Array>();
    for (uint32_t i = 0; i < NUMBEROFCOMPONENTS; ++i) {
        s->adMixture[i] = mixture.Get(i).As<Napi::Number>().DoubleValue();
    }
}

// Helper function to convert an AGA10STRUCT to a Napi::Object
Napi::Object AGA10STRUCTToObject(Napi::Env env, const AGA10STRUCT* s) {
    Napi::Object obj = Napi::Object::New(env);
    obj.Set("lStatus", Napi::Number::New(env, s->lStatus));
    obj.Set("bForceUpdate", Napi::Boolean::New(env, s->bForceUpdate));
    obj.Set("dPb", Napi::Number::New(env, s->dPb));
    obj.Set("dTb", Napi::Number::New(env, s->dTb));
    obj.Set("dPf", Napi::Number::New(env, s->dPf));
    obj.Set("dTf", Napi::Number::New(env, s->dTf));
    obj.Set("dMrx", Napi::Number::New(env, s->dMrx));
    obj.Set("dZb", Napi::Number::New(env, s->dZb));
    obj.Set("dZf", Napi::Number::New(env, s->dZf));
    obj.Set("dFpv", Napi::Number::New(env, s->dFpv));
    obj.Set("dDb", Napi::Number::New(env, s->dDb));
    obj.Set("dDf", Napi::Number::New(env, s->dDf));
    obj.Set("dRhob", Napi::Number::New(env, s->dRhob));
    obj.Set("dRhof", Napi::Number::New(env, s->dRhof));
    obj.Set("dRD_Ideal", Napi::Number::New(env, s->dRD_Ideal));
    obj.Set("dRD_Real", Napi::Number::New(env, s->dRD_Real));
    obj.Set("dHo", Napi::Number::New(env, s->dHo));
    obj.Set("dH", Napi::Number::New(env, s->dH));
    obj.Set("dS", Napi::Number::New(env, s->dS));
    obj.Set("dCpi", Napi::Number::New(env, s->dCpi));
    obj.Set("dCp", Napi::Number::New(env, s->dCp));
    obj.Set("dCv", Napi::Number::New(env, s->dCv));
    obj.Set("dk", Napi::Number::New(env, s->dk));
    obj.Set("dKappa", Napi::Number::New(env, s->dKappa));
    obj.Set("dSOS", Napi::Number::New(env, s->dSOS));
    obj.Set("dCstar", Napi::Number::New(env, s->dCstar));

    Napi::Array mixture = Napi::Array::New(env, NUMBEROFCOMPONENTS);
    for (uint32_t i = 0; i < NUMBEROFCOMPONENTS; ++i) {
        mixture[i] = Napi::Number::New(env, s->adMixture[i]);
    }
    obj.Set("adMixture", mixture);

    return obj;
}


Napi::Value AGA10_Init_Wrapped(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    int result = AGA10_Init();
    return Napi::Number::New(env, result);
}

Napi::Value AGA10_UnInit_Wrapped(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    int result = AGA10_UnInit();
    return Napi::Number::New(env, result);
}

Napi::Value SOS_Wrapped(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    if (info.Length() < 1 || !info[0].IsObject()) {
        Napi::TypeError::New(env, "Object expected").ThrowAsJavaScriptException();
        return env.Null();
    }

    AGA10STRUCT s;
    Napi::Object obj = info[0].As<Napi::Object>();
    ObjectToAGA10STRUCT(obj, &s);
    
    SOS(&s);

    // Update the object with the results
    Napi::Object resultObj = AGA10STRUCTToObject(env, &s);
    
    return resultObj;
}

Napi::Value Crit_Wrapped(const Napi::CallbackInfo& info) {
    Napi::Env env = info.Env();
    if (info.Length() < 2 || !info[0].IsObject() || !info[1].IsNumber()) {
        Napi::TypeError::New(env, "Object and number expected").ThrowAsJavaScriptException();
        return env.Null();
    }

    AGA10STRUCT s;
    Napi::Object obj = info[0].As<Napi::Object>();
    ObjectToAGA10STRUCT(obj, &s);
    double dPlenumVelocity = info[1].As<Napi::Number>().DoubleValue();

    Crit(&s, dPlenumVelocity);

    // Update the object with the results
    Napi::Object resultObj = AGA10STRUCTToObject(env, &s);

    return resultObj;
}

Napi::Object Init(Napi::Env env, Napi::Object exports) {
    exports.Set(Napi::String::New(env, "AGA10_Init"), Napi::Function::New(env, AGA10_Init_Wrapped));
    exports.Set(Napi::String::New(env, "AGA10_UnInit"), Napi::Function::New(env, AGA10_UnInit_Wrapped));
    exports.Set(Napi::String::New(env, "SOS"), Napi::Function::New(env, SOS_Wrapped));
    exports.Set(Napi::String::New(env, "Crit"), Napi::Function::New(env, Crit_Wrapped));
    return exports;
}

NODE_API_MODULE(aga10, Init)
